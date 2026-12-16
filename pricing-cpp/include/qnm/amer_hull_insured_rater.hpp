// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull insured inputs as supplied by the quoting front ends.
struct AmerHullInsuredInput {
    std::string insured_no{};
    std::string hull_ref{};
    std::string status_code{};
    std::string peril_code{};
    double sum_insured{};
    std::string settlement_date{};
    std::string effective_date{};
    std::string voyage_ref{};
    std::string insured_name{};
    std::string contact_email{};
};

/// AmerHullInsuredRater allocates amer hull insured for sanction screening.
class AmerHullInsuredRater {
public:
    explicit AmerHullInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullInsuredInput& in) const;
    double rateLoading(const AmerHullInsuredInput& in) const;
    double rateBrokerageByClass(const AmerHullInsuredInput& in) const;
    double rateLoadingByClass(const AmerHullInsuredInput& in) const;
    double rateLevyForPeril(const AmerHullInsuredInput& in) const;
    double rateExcessByClass(const AmerHullInsuredInput& in) const;
    double rateDiscount(const AmerHullInsuredInput& in) const;
    double rateBrokerageByAge(const AmerHullInsuredInput& in) const;
    double rateExcessForTerm(const AmerHullInsuredInput& in) const;
    double rateReserve(const AmerHullInsuredInput& in) const;
    double rateSurchargeForPeril(const AmerHullInsuredInput& in) const;
    double rateBrokerageForPeril(const AmerHullInsuredInput& in) const;
    double rateCommissionForPeril(const AmerHullInsuredInput& in) const;
    std::vector<std::string> validate(const AmerHullInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
