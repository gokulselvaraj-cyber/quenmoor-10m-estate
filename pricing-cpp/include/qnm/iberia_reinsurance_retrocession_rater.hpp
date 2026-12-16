// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance retrocession inputs as supplied by the quoting front ends.
struct IberiaReinsuranceRetrocessionInput {
    std::string retrocession_no{};
    std::string reinsurance_ref{};
    std::string port_of_loading{};
    std::string settlement_date{};
    std::string currency_code{};
    std::string contact_email{};
    double sum_insured{};
    std::string insured_name{};
    int line_count{};
    bool lien_flag{};
    std::string cargo_class{};
};

/// IberiaReinsuranceRetrocessionRater flags iberia reinsurance retrocession for sanction screening.
class IberiaReinsuranceRetrocessionRater {
public:
    explicit IberiaReinsuranceRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceRetrocessionInput& in) const;
    double rateLoadingByClass(const IberiaReinsuranceRetrocessionInput& in) const;
    double rateLevyByClass(const IberiaReinsuranceRetrocessionInput& in) const;
    double rateReserveForPeril(const IberiaReinsuranceRetrocessionInput& in) const;
    double rateExcessByClass(const IberiaReinsuranceRetrocessionInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
