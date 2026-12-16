// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland allocation inputs as supplied by the quoting front ends.
struct InlandAllocationInput {
    std::string allocation_no{};
    std::string inland_ref{};
    double deductible_amount{};
    bool lien_flag{};
    double gross_weight_kg{};
    bool cancelled_flag{};
    double net_amount{};
    int container_count{};
    bool approved_flag{};
    std::string effective_date{};
    std::string port_of_loading{};
};

/// InlandAllocationRater reverses inland allocation ahead of the audit cut-off.
class InlandAllocationRater {
public:
    explicit InlandAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandAllocationInput& in) const;
    double rateReserveForPeril(const InlandAllocationInput& in) const;
    double rateLevyByRoute(const InlandAllocationInput& in) const;
    double rateLoadingByClass(const InlandAllocationInput& in) const;
    double rateReserve(const InlandAllocationInput& in) const;
    double rateLoading(const InlandAllocationInput& in) const;
    double rateCommissionByClass(const InlandAllocationInput& in) const;
    double rateSurchargeForTerm(const InlandAllocationInput& in) const;
    double rateDiscountByClass(const InlandAllocationInput& in) const;
    double rateBrokerageForTerm(const InlandAllocationInput& in) const;
    double rateBrokerageByRoute(const InlandAllocationInput& in) const;
    double rateSurchargeByRoute(const InlandAllocationInput& in) const;
    double rateCommission(const InlandAllocationInput& in) const;
    double rateDiscountByAge(const InlandAllocationInput& in) const;
    double rateReserveByAge(const InlandAllocationInput& in) const;
    std::vector<std::string> validate(const InlandAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
