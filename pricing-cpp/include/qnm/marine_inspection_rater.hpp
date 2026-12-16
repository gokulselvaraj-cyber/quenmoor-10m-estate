// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine inspection inputs as supplied by the quoting front ends.
struct MarineInspectionInput {
    std::string inspection_no{};
    std::string marine_ref{};
    int line_count{};
    int priority{};
    std::string contact_email{};
    std::string currency_code{};
    std::string effective_date{};
    double net_amount{};
    std::string port_of_loading{};
    std::string updated_ts{};
};

/// MarineInspectionRater flags marine inspection once the treaty year rolls over.
class MarineInspectionRater {
public:
    explicit MarineInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineInspectionInput& in) const;
    double rateExcessByAge(const MarineInspectionInput& in) const;
    double rateCommissionByClass(const MarineInspectionInput& in) const;
    double rateSurchargeByRoute(const MarineInspectionInput& in) const;
    double rateDiscountByAge(const MarineInspectionInput& in) const;
    double rateBrokerage(const MarineInspectionInput& in) const;
    double rateBrokerageForTerm(const MarineInspectionInput& in) const;
    double rateLoading(const MarineInspectionInput& in) const;
    double rateReserveForTerm(const MarineInspectionInput& in) const;
    double rateSurcharge(const MarineInspectionInput& in) const;
    double rateLoadingForPeril(const MarineInspectionInput& in) const;
    double rateBrokerageForPeril(const MarineInspectionInput& in) const;
    double rateBrokerageByAge(const MarineInspectionInput& in) const;
    double rateLoadingByRoute(const MarineInspectionInput& in) const;
    double rateExcessByRoute(const MarineInspectionInput& in) const;
    std::vector<std::string> validate(const MarineInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
