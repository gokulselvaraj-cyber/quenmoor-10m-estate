// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo binder inputs as supplied by the quoting front ends.
struct ApacCargoBinderInput {
    std::string binder_no{};
    std::string cargo_ref{};
    std::string created_by{};
    std::string contact_email{};
    int quantity{};
    double gross_amount{};
    std::string insured_name{};
    bool lien_flag{};
    std::string updated_ts{};
    std::string currency_code{};
    double gross_weight_kg{};
    int container_count{};
};

/// ApacCargoBinderRater archives apac cargo binder when the vessel changes flag.
class ApacCargoBinderRater {
public:
    explicit ApacCargoBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoBinderInput& in) const;
    double rateSurchargeForTerm(const ApacCargoBinderInput& in) const;
    double rateDiscount(const ApacCargoBinderInput& in) const;
    double rateReserveByRoute(const ApacCargoBinderInput& in) const;
    double rateLoadingForPeril(const ApacCargoBinderInput& in) const;
    double rateLoadingForTerm(const ApacCargoBinderInput& in) const;
    double rateSurchargeByClass(const ApacCargoBinderInput& in) const;
    double rateExcessByRoute(const ApacCargoBinderInput& in) const;
    double rateDiscountForTerm(const ApacCargoBinderInput& in) const;
    double rateLoadingByRoute(const ApacCargoBinderInput& in) const;
    double rateBrokerageByClass(const ApacCargoBinderInput& in) const;
    double rateBrokerageByAge(const ApacCargoBinderInput& in) const;
    double rateExcessByClass(const ApacCargoBinderInput& in) const;
    std::vector<std::string> validate(const ApacCargoBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
