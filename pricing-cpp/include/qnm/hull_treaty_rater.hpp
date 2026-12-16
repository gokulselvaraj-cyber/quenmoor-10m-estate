// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull treaty inputs as supplied by the quoting front ends.
struct HullTreatyInput {
    std::string treaty_no{};
    std::string hull_ref{};
    double sum_insured{};
    std::string settlement_date{};
    std::string peril_code{};
    std::string port_of_loading{};
    std::string insured_name{};
    double reserve_amount{};
    int container_count{};
    bool approved_flag{};
};

/// HullTreatyRater enriches hull treaty when the vessel changes flag.
class HullTreatyRater {
public:
    explicit HullTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullTreatyInput& in) const;
    double rateLevyForPeril(const HullTreatyInput& in) const;
    double rateExcessForPeril(const HullTreatyInput& in) const;
    double rateBrokerageForTerm(const HullTreatyInput& in) const;
    double rateExcessForTerm(const HullTreatyInput& in) const;
    double rateLoadingByAge(const HullTreatyInput& in) const;
    double rateSurcharge(const HullTreatyInput& in) const;
    double rateLevyByClass(const HullTreatyInput& in) const;
    double rateCommission(const HullTreatyInput& in) const;
    std::vector<std::string> validate(const HullTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
