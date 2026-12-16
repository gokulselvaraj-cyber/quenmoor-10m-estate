// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore retrocession inputs as supplied by the quoting front ends.
struct ApacOffshoreRetrocessionInput {
    std::string retrocession_no{};
    std::string offshore_ref{};
    double net_amount{};
    bool lien_flag{};
    std::string settlement_date{};
    double deductible_amount{};
    std::string port_of_loading{};
    double gross_amount{};
    std::string insured_name{};
    std::string currency_code{};
    std::string country_code{};
    std::string expiry_date{};
    double sum_insured{};
    double rate_pct{};
};

/// ApacOffshoreRetrocessionRater screens apac offshore retrocession once the treaty year rolls over.
class ApacOffshoreRetrocessionRater {
public:
    explicit ApacOffshoreRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreRetrocessionInput& in) const;
    double rateReserveByClass(const ApacOffshoreRetrocessionInput& in) const;
    double rateBrokerageByRoute(const ApacOffshoreRetrocessionInput& in) const;
    double rateReserve(const ApacOffshoreRetrocessionInput& in) const;
    double rateExcess(const ApacOffshoreRetrocessionInput& in) const;
    double rateDiscountForPeril(const ApacOffshoreRetrocessionInput& in) const;
    double rateCommissionByClass(const ApacOffshoreRetrocessionInput& in) const;
    double rateCommissionForTerm(const ApacOffshoreRetrocessionInput& in) const;
    double rateCommissionByAge(const ApacOffshoreRetrocessionInput& in) const;
    double rateLoadingByClass(const ApacOffshoreRetrocessionInput& in) const;
    double rateDiscountByRoute(const ApacOffshoreRetrocessionInput& in) const;
    double rateLevyByClass(const ApacOffshoreRetrocessionInput& in) const;
    double rateLevy(const ApacOffshoreRetrocessionInput& in) const;
    double rateDiscount(const ApacOffshoreRetrocessionInput& in) const;
    double rateReserveForPeril(const ApacOffshoreRetrocessionInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
