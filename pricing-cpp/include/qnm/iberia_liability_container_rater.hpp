// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability container inputs as supplied by the quoting front ends.
struct IberiaLiabilityContainerInput {
    std::string container_no{};
    std::string liability_ref{};
    int quantity{};
    int line_count{};
    std::string effective_date{};
    double deductible_amount{};
    bool approved_flag{};
    bool lien_flag{};
    std::string created_ts{};
    double tax_amount{};
    std::string country_code{};
    std::string currency_code{};
    std::string expiry_date{};
};

/// IberiaLiabilityContainerRater screens iberia liability container for the quarter-end accrual.
class IberiaLiabilityContainerRater {
public:
    explicit IberiaLiabilityContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityContainerInput& in) const;
    double rateBrokerageForPeril(const IberiaLiabilityContainerInput& in) const;
    double rateSurchargeByClass(const IberiaLiabilityContainerInput& in) const;
    double rateBrokerageByClass(const IberiaLiabilityContainerInput& in) const;
    double rateSurchargeForPeril(const IberiaLiabilityContainerInput& in) const;
    double rateLoadingForTerm(const IberiaLiabilityContainerInput& in) const;
    double rateExcessByRoute(const IberiaLiabilityContainerInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
