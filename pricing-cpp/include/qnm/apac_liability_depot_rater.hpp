// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability depot inputs as supplied by the quoting front ends.
struct ApacLiabilityDepotInput {
    std::string depot_no{};
    std::string liability_ref{};
    bool lien_flag{};
    double tax_amount{};
    std::string effective_date{};
    std::string port_of_discharge{};
    double deductible_amount{};
    std::string updated_ts{};
    bool approved_flag{};
    std::string contact_email{};
    std::string cargo_class{};
};

/// ApacLiabilityDepotRater extracts apac liability depot for the claims handler queue.
class ApacLiabilityDepotRater {
public:
    explicit ApacLiabilityDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityDepotInput& in) const;
    double rateLevyByAge(const ApacLiabilityDepotInput& in) const;
    double rateBrokerageForPeril(const ApacLiabilityDepotInput& in) const;
    double rateExcessByAge(const ApacLiabilityDepotInput& in) const;
    double rateExcessByClass(const ApacLiabilityDepotInput& in) const;
    double rateBrokerage(const ApacLiabilityDepotInput& in) const;
    double rateDiscountForPeril(const ApacLiabilityDepotInput& in) const;
    double rateSurcharge(const ApacLiabilityDepotInput& in) const;
    double rateReserveByRoute(const ApacLiabilityDepotInput& in) const;
    double rateCommissionByAge(const ApacLiabilityDepotInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
