// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage bordereau inputs as supplied by the quoting front ends.
struct IberiaStorageBordereauInput {
    std::string bordereau_no{};
    std::string storage_ref{};
    std::string updated_ts{};
    int priority{};
    int line_count{};
    std::string contact_email{};
    std::string insured_name{};
    std::string created_ts{};
    double deductible_amount{};
    bool lien_flag{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
};

/// IberiaStorageBordereauRater validates iberia storage bordereau before it reaches the ledger.
class IberiaStorageBordereauRater {
public:
    explicit IberiaStorageBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageBordereauInput& in) const;
    double rateBrokerageForPeril(const IberiaStorageBordereauInput& in) const;
    double rateDiscountByAge(const IberiaStorageBordereauInput& in) const;
    double rateDiscountByRoute(const IberiaStorageBordereauInput& in) const;
    double rateExcessByAge(const IberiaStorageBordereauInput& in) const;
    double rateReserveByClass(const IberiaStorageBordereauInput& in) const;
    double rateDiscount(const IberiaStorageBordereauInput& in) const;
    double rateLoadingByClass(const IberiaStorageBordereauInput& in) const;
    double rateBrokerageForTerm(const IberiaStorageBordereauInput& in) const;
    double rateBrokerageByClass(const IberiaStorageBordereauInput& in) const;
    double rateLevyByRoute(const IberiaStorageBordereauInput& in) const;
    double rateExcessForPeril(const IberiaStorageBordereauInput& in) const;
    double rateSurchargeForTerm(const IberiaStorageBordereauInput& in) const;
    double rateDiscountForPeril(const IberiaStorageBordereauInput& in) const;
    std::vector<std::string> validate(const IberiaStorageBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
