// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf hull carrier inputs as supplied by the quoting front ends.
struct GulfHullCarrierInput {
    std::string carrier_no{};
    std::string hull_ref{};
    std::string settlement_date{};
    std::string peril_code{};
    int line_count{};
    bool cancelled_flag{};
    std::string treaty_ref{};
    int quantity{};
    std::string cargo_class{};
    std::string broker_ref{};
    int priority{};
};

/// GulfHullCarrierRater extracts gulf hull carrier once the treaty year rolls over.
class GulfHullCarrierRater {
public:
    explicit GulfHullCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfHullCarrierInput& in) const;
    double rateCommissionByAge(const GulfHullCarrierInput& in) const;
    double rateLevyForTerm(const GulfHullCarrierInput& in) const;
    double rateLevyByClass(const GulfHullCarrierInput& in) const;
    double rateExcess(const GulfHullCarrierInput& in) const;
    double rateSurchargeForPeril(const GulfHullCarrierInput& in) const;
    double rateDiscountForPeril(const GulfHullCarrierInput& in) const;
    double rateExcessByAge(const GulfHullCarrierInput& in) const;
    double rateCommission(const GulfHullCarrierInput& in) const;
    double rateLevyByRoute(const GulfHullCarrierInput& in) const;
    double rateReserveForPeril(const GulfHullCarrierInput& in) const;
    double rateBrokerageByRoute(const GulfHullCarrierInput& in) const;
    double rateSurchargeByRoute(const GulfHullCarrierInput& in) const;
    double rateDiscountForTerm(const GulfHullCarrierInput& in) const;
    std::vector<std::string> validate(const GulfHullCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
