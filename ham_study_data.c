// Study content for Ham Study. Plain ASCII only: the Flipper fonts have no
// symbols such as Greek letters or the ohm sign.
//
// Topics are short original summaries for the US Technician exam. They are not
// a copy of the NCVEC question pool. Always check current FCC rules (Part 97).

#include "ham_study.h"

static const HamStudyTopic rules_topics[] = {
    {"License classes",
     "The US has three amateur license classes: Technician, General and Amateur "
     "Extra. Each higher class adds HF privileges. Technician gives full VHF/UHF "
     "privileges above 50 MHz plus limited HF."},
    {"License term",
     "A license is valid for 10 years. After it expires there is a 2-year grace "
     "period to renew, but you may not transmit until it is renewed."},
    {"Identifying",
     "Give your call sign at least every 10 minutes during a contact and at the "
     "end of the communication. Use English or CW."},
    {"Control operator",
     "Every transmission needs a control operator: a licensed ham who is "
     "responsible for the station. The station can only use the privileges of "
     "the control operator's license class."},
    {"No business or codes",
     "Amateur radio is non-commercial. You may not be paid for operating, and "
     "messages may not be encoded to hide their meaning (except some control "
     "signals for satellites and models)."},
    {"Power limit",
     "Use the minimum power needed to communicate. The general maximum is 1500 W "
     "PEP output. Technicians are limited to 200 W PEP on their HF segments."},
};

static const HamStudyTopic operating_topics[] = {
    {"Phonetic alphabet",
     "Alfa Bravo Charlie Delta Echo Foxtrot Golf Hotel India Juliett Kilo Lima "
     "Mike November Oscar Papa Quebec Romeo Sierra Tango Uniform Victor Whiskey "
     "X-ray Yankee Zulu"},
    {"Common Q-codes",
     "QRM: man-made interference\nQRN: static/noise\nQRP: low power\nQRZ: who "
     "is calling me?\nQSL: I acknowledge receipt\nQSO: a contact\nQSY: change "
     "frequency\nQTH: my location"},
    {"Repeaters",
     "A repeater receives on one frequency and retransmits on another. The "
     "difference is the offset (often 600 kHz on 2 m, 5 MHz on 70 cm). Many "
     "repeaters need a CTCSS (PL) tone to open."},
    {"Simplex",
     "Simplex means transmitting and receiving on the same frequency, with no "
     "repeater. Use simplex when the other station is close enough, to keep "
     "repeaters free."},
    {"Calling CQ",
     "CQ is a general call to any station. Listen first to make sure the "
     "frequency is clear, then ask if it is in use before calling."},
    {"Emergencies",
     "In a real emergency where life or property is at risk, you may use any "
     "means of radio communication needed, even outside your privileges."},
};

static const HamStudyTopic electronics_topics[] = {
    {"Ohm's law",
     "E = I x R\nVoltage (volts) equals current (amps) times resistance (ohms).\n"
     "I = E / R\nR = E / I"},
    {"Power",
     "P = E x I\nPower (watts) equals voltage times current.\nExample: 12 V at "
     "2 A is 24 W."},
    {"Metric prefixes",
     "pico 10^-12\nnano 10^-9\nmicro 10^-6\nmilli 10^-3\nkilo 10^3\nmega 10^6\n"
     "giga 10^9\nExample: 1500 kHz = 1.5 MHz"},
    {"Series and parallel",
     "Resistors in series add: R = R1 + R2.\nIn parallel the total is smaller "
     "than the smallest: 1/R = 1/R1 + 1/R2.\nCapacitors work the opposite way."},
    {"Components",
     "Resistor: opposes current.\nCapacitor: stores energy in an electric "
     "field (farads).\nInductor: stores energy in a magnetic field (henrys).\n"
     "Diode: lets current flow one way."},
};

static const HamStudyTopic antenna_topics[] = {
    {"Wavelength",
     "Wavelength (meters) = 300 / frequency (MHz).\nExample: 146 MHz is about "
     "2 meters, which is why it is called the 2 m band."},
    {"Half-wave dipole",
     "Total length in feet is about 468 / frequency (MHz).\nExample: a 2 m "
     "dipole at 146 MHz is about 3.2 ft long."},
    {"Quarter-wave vertical",
     "Length in feet is about 234 / frequency (MHz).\nExample: at 146 MHz it is "
     "about 19 inches."},
    {"SWR",
     "Standing wave ratio shows how well the antenna matches the feed line. "
     "1:1 is a perfect match. Under 2:1 is usually fine for modern radios."},
    {"Feed line",
     "Coaxial cable is the most common feed line and is usually 50 ohms. Loss "
     "increases with frequency and with cable length."},
    {"Polarization",
     "Antennas are vertically or horizontally polarized. On VHF/UHF, use the "
     "same polarization as the other station: FM and repeaters use vertical."},
};

static const HamStudyTopic propagation_topics[] = {
    {"Line of sight",
     "VHF and UHF signals usually travel line of sight, a bit past the visual "
     "horizon. Height of the antenna matters more than power."},
    {"Ionosphere",
     "HF signals can bounce off the ionosphere and travel very long distances "
     "(skip). The F layer gives the longest skip. The D layer absorbs low HF "
     "signals during the day."},
    {"Sporadic E",
     "Patches of dense ionization in the E layer can briefly reflect 10 m, 6 m "
     "and sometimes 2 m signals over long distances, mostly in summer."},
    {"Tropospheric ducting",
     "Temperature inversions in the lower atmosphere can carry VHF and UHF "
     "signals hundreds of miles."},
    {"Multipath and picket fencing",
     "Reflections arriving at different times cause distortion (multipath). "
     "Rapid flutter on a mobile VHF signal is called picket fencing."},
};

static const HamStudyTopic band_topics[] = {
    {"6 meters",
     "50 to 54 MHz. Full Technician privileges. Called the magic band because "
     "of sporadic E openings."},
    {"2 meters",
     "144 to 148 MHz. The most popular VHF band, with lots of FM repeaters. "
     "146.52 MHz is the national FM simplex calling frequency."},
    {"1.25 meters",
     "222 to 225 MHz. Full Technician privileges."},
    {"70 centimeters",
     "420 to 450 MHz. Popular for repeaters and handheld radios. 446.000 MHz is "
     "the national FM simplex calling frequency."},
    {"10 meters (Tech)",
     "Technicians may use 28.000 to 28.300 MHz for CW and data and 28.300 to "
     "28.500 MHz for SSB phone, at up to 200 W PEP."},
    {"HF CW (Tech)",
     "Technicians may use CW on parts of 80 m (3.525-3.600 MHz), 40 m "
     "(7.025-7.125 MHz) and 15 m (21.025-21.200 MHz)."},
};

static const HamStudyTopic safety_topics[] = {
    {"RF exposure",
     "RF energy can heat body tissue. Exposure limits depend on frequency, "
     "power, distance and duty cycle. Limits are lowest around 30 to 300 MHz, "
     "where the body absorbs the most."},
    {"Station evaluation",
     "Stations must meet FCC RF exposure rules. You can evaluate with "
     "calculations, computer models or measurements."},
    {"Electrical safety",
     "Ground station equipment and use fuses in power leads. Never work on "
     "equipment while it is plugged in. Even small currents through the body "
     "can be fatal."},
    {"Towers and antennas",
     "Keep antennas well away from power lines. Wear a climbing harness and "
     "hard hat, and never climb alone."},
};

#define CATEGORY(name, topics) {name, topics, HAM_STUDY_ARRAY_SIZE(topics)}

const HamStudyCategory ham_study_categories[] = {
    CATEGORY("FCC Rules", rules_topics),
    CATEGORY("Operating", operating_topics),
    CATEGORY("Electronics", electronics_topics),
    CATEGORY("Antennas", antenna_topics),
    CATEGORY("Propagation", propagation_topics),
    CATEGORY("Bands (Tech)", band_topics),
    CATEGORY("Safety", safety_topics),
};

const size_t ham_study_category_count = HAM_STUDY_ARRAY_SIZE(ham_study_categories);
