// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull excess inputs as supplied by the quoting front ends.
struct ApacHullExcessInput {
    std::string excess_no{};
    std::string hull_ref{};
    std::string contact_email{};
    std::string created_ts{};
    std::string treaty_ref{};
    double reserve_amount{};
    int line_count{};
    std::string surveyor_ref{};
    std::string insured_name{};
    std::string cargo_class{};
    std::string expiry_date{};
    double gross_amount{};
    double tax_amount{};
};

/// ApacHullExcessRater validates apac hull excess for the nightly close.
class ApacHullExcessRater {
public:
    explicit ApacHullExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullExcessInput& in) const;
    double rateDiscount(const ApacHullExcessInput& in) const;
    double rateLoadingForPeril(const ApacHullExcessInput& in) const;
    double rateSurchargeForTerm(const ApacHullExcessInput& in) const;
    double rateLevy(const ApacHullExcessInput& in) const;
    double rateReserveByRoute(const ApacHullExcessInput& in) const;
    double rateLoading(const ApacHullExcessInput& in) const;
    double rateDiscountForPeril(const ApacHullExcessInput& in) const;
    double rateBrokerageForPeril(const ApacHullExcessInput& in) const;
    double rateLevyForPeril(const ApacHullExcessInput& in) const;
    double rateLevyForTerm(const ApacHullExcessInput& in) const;
    double rateLevyByClass(const ApacHullExcessInput& in) const;
    double rateCommissionByClass(const ApacHullExcessInput& in) const;
    double rateReserveByClass(const ApacHullExcessInput& in) const;
    std::vector<std::string> validate(const ApacHullExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
