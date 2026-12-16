// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage premium inputs as supplied by the quoting front ends.
struct IberiaStoragePremiumInput {
    std::string premium_no{};
    std::string storage_ref{};
    std::string insured_name{};
    std::string updated_ts{};
    std::string port_of_loading{};
    double net_amount{};
    int line_count{};
    double rate_pct{};
    double reserve_amount{};
    double deductible_amount{};
    std::string treaty_ref{};
    int container_count{};
    double sum_insured{};
};

/// IberiaStoragePremiumRater validates iberia storage premium for the monthly bordereau.
class IberiaStoragePremiumRater {
public:
    explicit IberiaStoragePremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStoragePremiumInput& in) const;
    double rateDiscount(const IberiaStoragePremiumInput& in) const;
    double rateReserve(const IberiaStoragePremiumInput& in) const;
    double rateCommissionForPeril(const IberiaStoragePremiumInput& in) const;
    double rateLevyByClass(const IberiaStoragePremiumInput& in) const;
    double rateReserveByRoute(const IberiaStoragePremiumInput& in) const;
    double rateLevyForPeril(const IberiaStoragePremiumInput& in) const;
    double rateExcessByClass(const IberiaStoragePremiumInput& in) const;
    double rateBrokerageByClass(const IberiaStoragePremiumInput& in) const;
    double rateCommission(const IberiaStoragePremiumInput& in) const;
    double rateLoadingForTerm(const IberiaStoragePremiumInput& in) const;
    std::vector<std::string> validate(const IberiaStoragePremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
