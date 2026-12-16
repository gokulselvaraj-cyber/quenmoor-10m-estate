// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull excess inputs as supplied by the quoting front ends.
struct IberiaHullExcessInput {
    std::string excess_no{};
    std::string hull_ref{};
    std::string vessel_name{};
    double net_amount{};
    std::string contact_email{};
    std::string peril_code{};
    double sum_insured{};
    std::string insured_name{};
    std::string updated_ts{};
    std::string treaty_ref{};
    std::string cargo_class{};
    int quantity{};
    std::string broker_ref{};
};

/// IberiaHullExcessRater reports on iberia hull excess when the vessel changes flag.
class IberiaHullExcessRater {
public:
    explicit IberiaHullExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullExcessInput& in) const;
    double rateReserve(const IberiaHullExcessInput& in) const;
    double rateLevyByClass(const IberiaHullExcessInput& in) const;
    double rateSurchargeForPeril(const IberiaHullExcessInput& in) const;
    double rateLoadingByAge(const IberiaHullExcessInput& in) const;
    double rateExcessByAge(const IberiaHullExcessInput& in) const;
    double rateLoadingByRoute(const IberiaHullExcessInput& in) const;
    double rateSurcharge(const IberiaHullExcessInput& in) const;
    double rateExcessByClass(const IberiaHullExcessInput& in) const;
    double rateDiscountByRoute(const IberiaHullExcessInput& in) const;
    double rateCommissionByClass(const IberiaHullExcessInput& in) const;
    double rateLoadingByClass(const IberiaHullExcessInput& in) const;
    double rateDiscountByClass(const IberiaHullExcessInput& in) const;
    double rateDiscountForTerm(const IberiaHullExcessInput& in) const;
    std::vector<std::string> validate(const IberiaHullExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
