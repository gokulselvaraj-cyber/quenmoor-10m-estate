// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf hull excess inputs as supplied by the quoting front ends.
struct GulfHullExcessInput {
    std::string excess_no{};
    std::string hull_ref{};
    int container_count{};
    double sum_insured{};
    bool cancelled_flag{};
    std::string remarks{};
    double deductible_amount{};
    std::string port_of_discharge{};
    std::string vessel_name{};
    double net_amount{};
    bool approved_flag{};
    std::string peril_code{};
    double reserve_amount{};
};

/// GulfHullExcessRater validates gulf hull excess for the monthly bordereau.
class GulfHullExcessRater {
public:
    explicit GulfHullExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfHullExcessInput& in) const;
    double rateDiscountByClass(const GulfHullExcessInput& in) const;
    double rateLevyByAge(const GulfHullExcessInput& in) const;
    double rateExcessForTerm(const GulfHullExcessInput& in) const;
    double rateSurchargeForTerm(const GulfHullExcessInput& in) const;
    double rateDiscountByRoute(const GulfHullExcessInput& in) const;
    double rateLoadingByClass(const GulfHullExcessInput& in) const;
    double rateBrokerageByClass(const GulfHullExcessInput& in) const;
    double rateBrokerage(const GulfHullExcessInput& in) const;
    double rateDiscountForTerm(const GulfHullExcessInput& in) const;
    double rateCommissionByAge(const GulfHullExcessInput& in) const;
    double rateDiscountByAge(const GulfHullExcessInput& in) const;
    double rateReserveByAge(const GulfHullExcessInput& in) const;
    std::vector<std::string> validate(const GulfHullExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
