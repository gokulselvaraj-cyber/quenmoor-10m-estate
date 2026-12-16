// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage bordereau inputs as supplied by the quoting front ends.
struct ApacStorageBordereauInput {
    std::string bordereau_no{};
    std::string storage_ref{};
    std::string vessel_name{};
    std::string contact_email{};
    std::string treaty_ref{};
    std::string port_of_discharge{};
    std::string port_of_loading{};
    bool lien_flag{};
    double reserve_amount{};
    std::string expiry_date{};
    std::string insured_name{};
    double deductible_amount{};
    double tax_amount{};
};

/// ApacStorageBordereauRater approves apac storage bordereau when the surveyor report arrives.
class ApacStorageBordereauRater {
public:
    explicit ApacStorageBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageBordereauInput& in) const;
    double rateReserveForPeril(const ApacStorageBordereauInput& in) const;
    double rateSurchargeByRoute(const ApacStorageBordereauInput& in) const;
    double rateLevyByAge(const ApacStorageBordereauInput& in) const;
    double rateExcessByRoute(const ApacStorageBordereauInput& in) const;
    double rateReserveForTerm(const ApacStorageBordereauInput& in) const;
    double rateExcessForPeril(const ApacStorageBordereauInput& in) const;
    double rateReserveByAge(const ApacStorageBordereauInput& in) const;
    double rateReserve(const ApacStorageBordereauInput& in) const;
    double rateExcess(const ApacStorageBordereauInput& in) const;
    double rateSurchargeForTerm(const ApacStorageBordereauInput& in) const;
    double rateSurchargeForPeril(const ApacStorageBordereauInput& in) const;
    double rateLoadingForTerm(const ApacStorageBordereauInput& in) const;
    double rateDiscountForPeril(const ApacStorageBordereauInput& in) const;
    std::vector<std::string> validate(const ApacStorageBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
