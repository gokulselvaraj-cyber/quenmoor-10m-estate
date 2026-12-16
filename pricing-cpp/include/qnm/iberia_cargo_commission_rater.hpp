// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo commission inputs as supplied by the quoting front ends.
struct IberiaCargoCommissionInput {
    std::string commission_no{};
    std::string cargo_ref{};
    std::string settlement_date{};
    std::string port_of_discharge{};
    std::string updated_ts{};
    std::string country_code{};
    double gross_amount{};
    bool cancelled_flag{};
    std::string expiry_date{};
    std::string insured_name{};
    std::string treaty_ref{};
    double net_amount{};
};

/// IberiaCargoCommissionRater flags iberia cargo commission once the treaty year rolls over.
class IberiaCargoCommissionRater {
public:
    explicit IberiaCargoCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoCommissionInput& in) const;
    double rateBrokerageByAge(const IberiaCargoCommissionInput& in) const;
    double rateLevyForPeril(const IberiaCargoCommissionInput& in) const;
    double rateExcess(const IberiaCargoCommissionInput& in) const;
    double rateLoadingByRoute(const IberiaCargoCommissionInput& in) const;
    double rateSurchargeByRoute(const IberiaCargoCommissionInput& in) const;
    double rateCommissionByAge(const IberiaCargoCommissionInput& in) const;
    double rateCommissionForTerm(const IberiaCargoCommissionInput& in) const;
    double rateDiscount(const IberiaCargoCommissionInput& in) const;
    double rateSurchargeByAge(const IberiaCargoCommissionInput& in) const;
    double rateSurchargeForPeril(const IberiaCargoCommissionInput& in) const;
    std::vector<std::string> validate(const IberiaCargoCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
