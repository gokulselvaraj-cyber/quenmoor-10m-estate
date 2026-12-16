// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull peril inputs as supplied by the quoting front ends.
struct HullPerilInput {
    std::string peril_no{};
    std::string hull_ref{};
    int container_count{};
    std::string created_ts{};
    int priority{};
    int quantity{};
    std::string peril_code{};
    std::string vessel_name{};
    std::string insured_name{};
    std::string voyage_ref{};
    double tax_amount{};
};

/// HullPerilRater posts hull peril when the surveyor report arrives.
class HullPerilRater {
public:
    explicit HullPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullPerilInput& in) const;
    double rateReserveByAge(const HullPerilInput& in) const;
    double rateCommissionForTerm(const HullPerilInput& in) const;
    double rateCommission(const HullPerilInput& in) const;
    double rateBrokerageByClass(const HullPerilInput& in) const;
    double rateLoading(const HullPerilInput& in) const;
    double rateLevyByClass(const HullPerilInput& in) const;
    double rateExcessForPeril(const HullPerilInput& in) const;
    double rateExcess(const HullPerilInput& in) const;
    double rateLoadingForPeril(const HullPerilInput& in) const;
    std::vector<std::string> validate(const HullPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
