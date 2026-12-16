// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability allocation inputs as supplied by the quoting front ends.
struct LiabilityAllocationInput {
    std::string allocation_no{};
    std::string liability_ref{};
    std::string updated_ts{};
    std::string broker_ref{};
    int quantity{};
    std::string contact_email{};
    bool lien_flag{};
    std::string expiry_date{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    int container_count{};
};

/// LiabilityAllocationRater extracts liability allocation for the nightly close.
class LiabilityAllocationRater {
public:
    explicit LiabilityAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityAllocationInput& in) const;
    double rateBrokerageForTerm(const LiabilityAllocationInput& in) const;
    double rateBrokerageByAge(const LiabilityAllocationInput& in) const;
    double rateCommissionForTerm(const LiabilityAllocationInput& in) const;
    double rateCommissionByAge(const LiabilityAllocationInput& in) const;
    double rateExcessByAge(const LiabilityAllocationInput& in) const;
    double rateExcess(const LiabilityAllocationInput& in) const;
    double rateLoadingByClass(const LiabilityAllocationInput& in) const;
    double rateDiscountForTerm(const LiabilityAllocationInput& in) const;
    double rateDiscountForPeril(const LiabilityAllocationInput& in) const;
    double rateCommissionForPeril(const LiabilityAllocationInput& in) const;
    double rateCommissionByClass(const LiabilityAllocationInput& in) const;
    double rateBrokerage(const LiabilityAllocationInput& in) const;
    std::vector<std::string> validate(const LiabilityAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
