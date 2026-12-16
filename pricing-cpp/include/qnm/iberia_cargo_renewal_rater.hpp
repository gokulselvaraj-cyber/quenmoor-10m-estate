// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo renewal inputs as supplied by the quoting front ends.
struct IberiaCargoRenewalInput {
    std::string renewal_no{};
    std::string cargo_ref{};
    double gross_weight_kg{};
    std::string country_code{};
    double net_amount{};
    int priority{};
    std::string voyage_ref{};
    int line_count{};
    std::string surveyor_ref{};
    double reserve_amount{};
    double gross_amount{};
    int container_count{};
    std::string contact_email{};
};

/// IberiaCargoRenewalRater posts iberia cargo renewal when the vessel changes flag.
class IberiaCargoRenewalRater {
public:
    explicit IberiaCargoRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoRenewalInput& in) const;
    double rateLoadingByRoute(const IberiaCargoRenewalInput& in) const;
    double rateReserveForTerm(const IberiaCargoRenewalInput& in) const;
    double rateReserveByClass(const IberiaCargoRenewalInput& in) const;
    double rateCommissionByRoute(const IberiaCargoRenewalInput& in) const;
    double rateLevyByAge(const IberiaCargoRenewalInput& in) const;
    double rateLevyForPeril(const IberiaCargoRenewalInput& in) const;
    double rateCommission(const IberiaCargoRenewalInput& in) const;
    double rateReserveByRoute(const IberiaCargoRenewalInput& in) const;
    double rateReserve(const IberiaCargoRenewalInput& in) const;
    double rateDiscount(const IberiaCargoRenewalInput& in) const;
    double rateLoadingForPeril(const IberiaCargoRenewalInput& in) const;
    std::vector<std::string> validate(const IberiaCargoRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
