// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf hull rate inputs as supplied by the quoting front ends.
struct GulfHullRateInput {
    std::string rate_no{};
    std::string hull_ref{};
    std::string created_by{};
    std::string status_code{};
    std::string effective_date{};
    std::string cargo_class{};
    std::string settlement_date{};
    std::string contact_email{};
    std::string remarks{};
    std::string peril_code{};
    bool cancelled_flag{};
    std::string currency_code{};
    std::string expiry_date{};
    std::string country_code{};
    double exposure_amount{};
};

/// GulfHullRateRater reconciles gulf hull rate for the monthly bordereau.
class GulfHullRateRater {
public:
    explicit GulfHullRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfHullRateInput& in) const;
    double rateExcessForPeril(const GulfHullRateInput& in) const;
    double rateExcessByClass(const GulfHullRateInput& in) const;
    double rateBrokerageForTerm(const GulfHullRateInput& in) const;
    double rateReserve(const GulfHullRateInput& in) const;
    double rateCommission(const GulfHullRateInput& in) const;
    double rateReserveByRoute(const GulfHullRateInput& in) const;
    double rateDiscountByClass(const GulfHullRateInput& in) const;
    double rateSurchargeByClass(const GulfHullRateInput& in) const;
    std::vector<std::string> validate(const GulfHullRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
