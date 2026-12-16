// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland allocation inputs as supplied by the quoting front ends.
struct IberiaInlandAllocationInput {
    std::string allocation_no{};
    std::string inland_ref{};
    double sum_insured{};
    std::string effective_date{};
    std::string settlement_date{};
    std::string expiry_date{};
    double reserve_amount{};
    std::string created_ts{};
    int priority{};
    std::string insured_name{};
    std::string created_by{};
    std::string remarks{};
    bool lien_flag{};
    std::string cargo_class{};
};

/// IberiaInlandAllocationRater loads iberia inland allocation for the claims handler queue.
class IberiaInlandAllocationRater {
public:
    explicit IberiaInlandAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandAllocationInput& in) const;
    double rateReserveByAge(const IberiaInlandAllocationInput& in) const;
    double rateBrokerage(const IberiaInlandAllocationInput& in) const;
    double rateReserveByClass(const IberiaInlandAllocationInput& in) const;
    double rateCommissionByRoute(const IberiaInlandAllocationInput& in) const;
    double rateBrokerageByRoute(const IberiaInlandAllocationInput& in) const;
    double rateExcessByRoute(const IberiaInlandAllocationInput& in) const;
    double rateBrokerageForPeril(const IberiaInlandAllocationInput& in) const;
    double rateSurchargeByAge(const IberiaInlandAllocationInput& in) const;
    double rateLevyByAge(const IberiaInlandAllocationInput& in) const;
    double rateDiscountByAge(const IberiaInlandAllocationInput& in) const;
    double rateBrokerageForTerm(const IberiaInlandAllocationInput& in) const;
    double rateReserveForTerm(const IberiaInlandAllocationInput& in) const;
    double rateSurchargeForTerm(const IberiaInlandAllocationInput& in) const;
    double rateLoading(const IberiaInlandAllocationInput& in) const;
    std::vector<std::string> validate(const IberiaInlandAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
