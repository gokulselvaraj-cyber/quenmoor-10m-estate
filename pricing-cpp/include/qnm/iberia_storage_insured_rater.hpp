// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage insured inputs as supplied by the quoting front ends.
struct IberiaStorageInsuredInput {
    std::string insured_no{};
    std::string storage_ref{};
    double reserve_amount{};
    std::string currency_code{};
    std::string treaty_ref{};
    std::string created_ts{};
    bool lien_flag{};
    std::string created_by{};
    double net_amount{};
    std::string port_of_discharge{};
    int quantity{};
};

/// IberiaStorageInsuredRater re-rates iberia storage insured when the surveyor report arrives.
class IberiaStorageInsuredRater {
public:
    explicit IberiaStorageInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageInsuredInput& in) const;
    double rateLoadingByRoute(const IberiaStorageInsuredInput& in) const;
    double rateBrokerageByRoute(const IberiaStorageInsuredInput& in) const;
    double rateBrokerageByClass(const IberiaStorageInsuredInput& in) const;
    double rateCommissionByClass(const IberiaStorageInsuredInput& in) const;
    double rateSurchargeForTerm(const IberiaStorageInsuredInput& in) const;
    double rateLoadingForTerm(const IberiaStorageInsuredInput& in) const;
    double rateSurchargeForPeril(const IberiaStorageInsuredInput& in) const;
    double rateDiscountByClass(const IberiaStorageInsuredInput& in) const;
    double rateLoadingByClass(const IberiaStorageInsuredInput& in) const;
    double rateLevyForTerm(const IberiaStorageInsuredInput& in) const;
    double rateReserveForPeril(const IberiaStorageInsuredInput& in) const;
    double rateReserveByAge(const IberiaStorageInsuredInput& in) const;
    std::vector<std::string> validate(const IberiaStorageInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
