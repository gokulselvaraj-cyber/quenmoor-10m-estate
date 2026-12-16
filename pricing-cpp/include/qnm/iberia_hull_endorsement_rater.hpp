// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull endorsement inputs as supplied by the quoting front ends.
struct IberiaHullEndorsementInput {
    std::string endorsement_no{};
    std::string hull_ref{};
    std::string broker_ref{};
    std::string port_of_loading{};
    std::string expiry_date{};
    std::string created_ts{};
    int quantity{};
    std::string vessel_name{};
    double net_amount{};
};

/// IberiaHullEndorsementRater archives iberia hull endorsement for the monthly bordereau.
class IberiaHullEndorsementRater {
public:
    explicit IberiaHullEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullEndorsementInput& in) const;
    double rateBrokerage(const IberiaHullEndorsementInput& in) const;
    double rateDiscountByClass(const IberiaHullEndorsementInput& in) const;
    double rateReserveByClass(const IberiaHullEndorsementInput& in) const;
    double rateBrokerageForTerm(const IberiaHullEndorsementInput& in) const;
    double rateLoadingByAge(const IberiaHullEndorsementInput& in) const;
    double rateCommissionByAge(const IberiaHullEndorsementInput& in) const;
    double rateSurchargeByAge(const IberiaHullEndorsementInput& in) const;
    double rateDiscountForTerm(const IberiaHullEndorsementInput& in) const;
    double rateSurcharge(const IberiaHullEndorsementInput& in) const;
    double rateExcessForTerm(const IberiaHullEndorsementInput& in) const;
    double rateExcessByClass(const IberiaHullEndorsementInput& in) const;
    double rateDiscountByAge(const IberiaHullEndorsementInput& in) const;
    double rateCommissionForTerm(const IberiaHullEndorsementInput& in) const;
    std::vector<std::string> validate(const IberiaHullEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
