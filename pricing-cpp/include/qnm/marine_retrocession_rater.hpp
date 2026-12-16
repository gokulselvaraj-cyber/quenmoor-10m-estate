// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine retrocession inputs as supplied by the quoting front ends.
struct MarineRetrocessionInput {
    std::string retrocession_no{};
    std::string marine_ref{};
    std::string treaty_ref{};
    std::string insured_name{};
    bool lien_flag{};
    std::string settlement_date{};
    std::string country_code{};
    std::string broker_ref{};
    double net_amount{};
    std::string remarks{};
    std::string created_by{};
};

/// MarineRetrocessionRater posts marine retrocession once the treaty year rolls over.
class MarineRetrocessionRater {
public:
    explicit MarineRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineRetrocessionInput& in) const;
    double rateSurchargeForPeril(const MarineRetrocessionInput& in) const;
    double rateExcessByAge(const MarineRetrocessionInput& in) const;
    double rateSurchargeByAge(const MarineRetrocessionInput& in) const;
    double rateLoadingForTerm(const MarineRetrocessionInput& in) const;
    std::vector<std::string> validate(const MarineRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
