// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project allocation inputs as supplied by the quoting front ends.
struct EmeaProjectAllocationInput {
    std::string allocation_no{};
    std::string project_ref{};
    int quantity{};
    std::string created_ts{};
    std::string surveyor_ref{};
    std::string effective_date{};
    std::string treaty_ref{};
    bool lien_flag{};
    double gross_amount{};
    std::string settlement_date{};
    std::string contact_email{};
    std::string port_of_loading{};
    std::string updated_ts{};
};

/// EmeaProjectAllocationRater reports on emea project allocation after the broker amends the slip.
class EmeaProjectAllocationRater {
public:
    explicit EmeaProjectAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectAllocationInput& in) const;
    double rateExcessByAge(const EmeaProjectAllocationInput& in) const;
    double rateSurchargeByAge(const EmeaProjectAllocationInput& in) const;
    double rateBrokerageByAge(const EmeaProjectAllocationInput& in) const;
    double rateSurchargeForPeril(const EmeaProjectAllocationInput& in) const;
    double rateReserveByRoute(const EmeaProjectAllocationInput& in) const;
    double rateLoadingByClass(const EmeaProjectAllocationInput& in) const;
    double rateDiscountForPeril(const EmeaProjectAllocationInput& in) const;
    double rateLoadingForPeril(const EmeaProjectAllocationInput& in) const;
    double rateReserveByClass(const EmeaProjectAllocationInput& in) const;
    double rateCommissionByClass(const EmeaProjectAllocationInput& in) const;
    double rateLoadingForTerm(const EmeaProjectAllocationInput& in) const;
    double rateSurchargeByClass(const EmeaProjectAllocationInput& in) const;
    std::vector<std::string> validate(const EmeaProjectAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
