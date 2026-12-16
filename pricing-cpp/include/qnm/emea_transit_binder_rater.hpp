// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit binder inputs as supplied by the quoting front ends.
struct EmeaTransitBinderInput {
    std::string binder_no{};
    std::string transit_ref{};
    std::string created_ts{};
    double net_amount{};
    std::string insured_name{};
    std::string cargo_class{};
    std::string created_by{};
    std::string vessel_name{};
    bool cancelled_flag{};
    std::string peril_code{};
    std::string currency_code{};
    std::string updated_ts{};
};

/// EmeaTransitBinderRater loads emea transit binder so finance can reconcile.
class EmeaTransitBinderRater {
public:
    explicit EmeaTransitBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitBinderInput& in) const;
    double rateExcessForPeril(const EmeaTransitBinderInput& in) const;
    double rateLoading(const EmeaTransitBinderInput& in) const;
    double rateBrokerageByRoute(const EmeaTransitBinderInput& in) const;
    double rateSurcharge(const EmeaTransitBinderInput& in) const;
    double rateDiscountByAge(const EmeaTransitBinderInput& in) const;
    double rateLoadingByClass(const EmeaTransitBinderInput& in) const;
    double rateDiscountByClass(const EmeaTransitBinderInput& in) const;
    double rateSurchargeByRoute(const EmeaTransitBinderInput& in) const;
    double rateLevy(const EmeaTransitBinderInput& in) const;
    double rateExcessByAge(const EmeaTransitBinderInput& in) const;
    std::vector<std::string> validate(const EmeaTransitBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
