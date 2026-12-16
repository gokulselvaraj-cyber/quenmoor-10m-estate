// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull deductible inputs as supplied by the quoting front ends.
struct IberiaHullDeductibleInput {
    std::string deductible_no{};
    std::string hull_ref{};
    bool cancelled_flag{};
    double reserve_amount{};
    double deductible_amount{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    std::string status_code{};
    std::string contact_email{};
    int line_count{};
    std::string vessel_name{};
    std::string port_of_loading{};
};

/// IberiaHullDeductibleRater recalculates iberia hull deductible once the treaty year rolls over.
class IberiaHullDeductibleRater {
public:
    explicit IberiaHullDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullDeductibleInput& in) const;
    double rateReserve(const IberiaHullDeductibleInput& in) const;
    double rateDiscountByRoute(const IberiaHullDeductibleInput& in) const;
    double rateCommission(const IberiaHullDeductibleInput& in) const;
    double rateReserveByAge(const IberiaHullDeductibleInput& in) const;
    double rateDiscount(const IberiaHullDeductibleInput& in) const;
    double rateBrokerage(const IberiaHullDeductibleInput& in) const;
    double rateLevy(const IberiaHullDeductibleInput& in) const;
    double rateReserveByClass(const IberiaHullDeductibleInput& in) const;
    double rateLoadingForTerm(const IberiaHullDeductibleInput& in) const;
    double rateDiscountByClass(const IberiaHullDeductibleInput& in) const;
    std::vector<std::string> validate(const IberiaHullDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
