// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance endorsement inputs as supplied by the quoting front ends.
struct NordicReinsuranceEndorsementInput {
    std::string endorsement_no{};
    std::string reinsurance_ref{};
    double reserve_amount{};
    std::string updated_ts{};
    bool approved_flag{};
    int line_count{};
    std::string insured_name{};
    std::string created_ts{};
    std::string effective_date{};
    std::string remarks{};
};

/// NordicReinsuranceEndorsementRater re-rates nordic reinsurance endorsement for the quarter-end accrual.
class NordicReinsuranceEndorsementRater {
public:
    explicit NordicReinsuranceEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceEndorsementInput& in) const;
    double rateExcessByRoute(const NordicReinsuranceEndorsementInput& in) const;
    double rateCommissionForPeril(const NordicReinsuranceEndorsementInput& in) const;
    double rateDiscount(const NordicReinsuranceEndorsementInput& in) const;
    double rateLoadingForTerm(const NordicReinsuranceEndorsementInput& in) const;
    double rateDiscountByClass(const NordicReinsuranceEndorsementInput& in) const;
    double rateLoadingByAge(const NordicReinsuranceEndorsementInput& in) const;
    double rateReserve(const NordicReinsuranceEndorsementInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
