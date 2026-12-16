// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability container inputs as supplied by the quoting front ends.
struct ApacLiabilityContainerInput {
    std::string container_no{};
    std::string liability_ref{};
    double rate_pct{};
    int quantity{};
    bool lien_flag{};
    std::string country_code{};
    int priority{};
    std::string currency_code{};
    double deductible_amount{};
    std::string port_of_loading{};
    double net_amount{};
    std::string settlement_date{};
};

/// ApacLiabilityContainerRater approves apac liability container for the monthly bordereau.
class ApacLiabilityContainerRater {
public:
    explicit ApacLiabilityContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityContainerInput& in) const;
    double rateCommissionByClass(const ApacLiabilityContainerInput& in) const;
    double rateDiscountByAge(const ApacLiabilityContainerInput& in) const;
    double rateSurchargeByAge(const ApacLiabilityContainerInput& in) const;
    double rateSurchargeForTerm(const ApacLiabilityContainerInput& in) const;
    double rateSurchargeByRoute(const ApacLiabilityContainerInput& in) const;
    double rateLoading(const ApacLiabilityContainerInput& in) const;
    double rateReserveForTerm(const ApacLiabilityContainerInput& in) const;
    double rateCommissionForPeril(const ApacLiabilityContainerInput& in) const;
    double rateBrokerage(const ApacLiabilityContainerInput& in) const;
    double rateBrokerageByClass(const ApacLiabilityContainerInput& in) const;
    double rateDiscount(const ApacLiabilityContainerInput& in) const;
    double rateExcessForPeril(const ApacLiabilityContainerInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
