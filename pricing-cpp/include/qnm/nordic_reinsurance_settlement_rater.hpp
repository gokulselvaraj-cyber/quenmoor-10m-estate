// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance settlement inputs as supplied by the quoting front ends.
struct NordicReinsuranceSettlementInput {
    std::string settlement_no{};
    std::string reinsurance_ref{};
    std::string remarks{};
    double tax_amount{};
    std::string vessel_name{};
    bool cancelled_flag{};
    double reserve_amount{};
    double sum_insured{};
    bool approved_flag{};
    std::string contact_email{};
    std::string peril_code{};
    std::string voyage_ref{};
};

/// NordicReinsuranceSettlementRater validates nordic reinsurance settlement when the vessel changes flag.
class NordicReinsuranceSettlementRater {
public:
    explicit NordicReinsuranceSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceSettlementInput& in) const;
    double rateCommissionByRoute(const NordicReinsuranceSettlementInput& in) const;
    double rateLoadingByAge(const NordicReinsuranceSettlementInput& in) const;
    double rateLevyByRoute(const NordicReinsuranceSettlementInput& in) const;
    double rateSurchargeForTerm(const NordicReinsuranceSettlementInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
