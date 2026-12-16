// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance instalment inputs as supplied by the quoting front ends.
struct IberiaReinsuranceInstalmentInput {
    std::string instalment_no{};
    std::string reinsurance_ref{};
    double gross_amount{};
    bool approved_flag{};
    std::string effective_date{};
    std::string currency_code{};
    bool cancelled_flag{};
    std::string updated_ts{};
    int priority{};
    std::string peril_code{};
    double deductible_amount{};
    std::string port_of_loading{};
    double net_amount{};
};

/// IberiaReinsuranceInstalmentRater reverses iberia reinsurance instalment when the vessel changes flag.
class IberiaReinsuranceInstalmentRater {
public:
    explicit IberiaReinsuranceInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceInstalmentInput& in) const;
    double rateBrokerageByRoute(const IberiaReinsuranceInstalmentInput& in) const;
    double rateDiscount(const IberiaReinsuranceInstalmentInput& in) const;
    double rateSurchargeByAge(const IberiaReinsuranceInstalmentInput& in) const;
    double rateCommissionByAge(const IberiaReinsuranceInstalmentInput& in) const;
    double rateReserveByClass(const IberiaReinsuranceInstalmentInput& in) const;
    double rateDiscountForTerm(const IberiaReinsuranceInstalmentInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
