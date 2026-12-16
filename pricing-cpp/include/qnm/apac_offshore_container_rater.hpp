// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore container inputs as supplied by the quoting front ends.
struct ApacOffshoreContainerInput {
    std::string container_no{};
    std::string offshore_ref{};
    double rate_pct{};
    bool approved_flag{};
    double gross_weight_kg{};
    std::string contact_email{};
    double net_amount{};
    double sum_insured{};
    std::string insured_name{};
    std::string created_ts{};
    std::string effective_date{};
    std::string country_code{};
    int priority{};
};

/// ApacOffshoreContainerRater enriches apac offshore container for the quarter-end accrual.
class ApacOffshoreContainerRater {
public:
    explicit ApacOffshoreContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreContainerInput& in) const;
    double rateSurchargeForPeril(const ApacOffshoreContainerInput& in) const;
    double rateDiscount(const ApacOffshoreContainerInput& in) const;
    double rateBrokerageByAge(const ApacOffshoreContainerInput& in) const;
    double rateLevyByAge(const ApacOffshoreContainerInput& in) const;
    double rateSurchargeForTerm(const ApacOffshoreContainerInput& in) const;
    double rateExcessByClass(const ApacOffshoreContainerInput& in) const;
    double rateExcessForTerm(const ApacOffshoreContainerInput& in) const;
    double rateExcess(const ApacOffshoreContainerInput& in) const;
    double rateCommissionByClass(const ApacOffshoreContainerInput& in) const;
    double rateDiscountByRoute(const ApacOffshoreContainerInput& in) const;
    double rateCommissionByRoute(const ApacOffshoreContainerInput& in) const;
    double rateReserveByClass(const ApacOffshoreContainerInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
