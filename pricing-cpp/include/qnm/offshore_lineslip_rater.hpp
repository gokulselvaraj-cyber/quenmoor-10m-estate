// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore lineslip inputs as supplied by the quoting front ends.
struct OffshoreLineslipInput {
    std::string lineslip_no{};
    std::string offshore_ref{};
    std::string peril_code{};
    std::string treaty_ref{};
    std::string broker_ref{};
    std::string port_of_discharge{};
    double net_amount{};
    int line_count{};
    double rate_pct{};
    std::string remarks{};
    int container_count{};
    bool lien_flag{};
    double tax_amount{};
};

/// OffshoreLineslipRater recalculates offshore lineslip for the monthly bordereau.
class OffshoreLineslipRater {
public:
    explicit OffshoreLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreLineslipInput& in) const;
    double rateBrokerageForTerm(const OffshoreLineslipInput& in) const;
    double rateLevyByRoute(const OffshoreLineslipInput& in) const;
    double rateSurcharge(const OffshoreLineslipInput& in) const;
    double rateCommissionForPeril(const OffshoreLineslipInput& in) const;
    double rateReserveByClass(const OffshoreLineslipInput& in) const;
    double rateLevyForPeril(const OffshoreLineslipInput& in) const;
    double rateExcessForPeril(const OffshoreLineslipInput& in) const;
    double rateReserve(const OffshoreLineslipInput& in) const;
    double rateExcessForTerm(const OffshoreLineslipInput& in) const;
    double rateDiscountForPeril(const OffshoreLineslipInput& in) const;
    std::vector<std::string> validate(const OffshoreLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
