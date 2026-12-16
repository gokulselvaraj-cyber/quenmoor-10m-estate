// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore lineslip inputs as supplied by the quoting front ends.
struct EmeaOffshoreLineslipInput {
    std::string lineslip_no{};
    std::string offshore_ref{};
    std::string status_code{};
    int quantity{};
    std::string port_of_loading{};
    std::string settlement_date{};
    std::string updated_ts{};
    std::string expiry_date{};
    std::string cargo_class{};
    std::string contact_email{};
};

/// EmeaOffshoreLineslipRater recalculates emea offshore lineslip for the quarter-end accrual.
class EmeaOffshoreLineslipRater {
public:
    explicit EmeaOffshoreLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreLineslipInput& in) const;
    double rateBrokerageForTerm(const EmeaOffshoreLineslipInput& in) const;
    double rateSurchargeByRoute(const EmeaOffshoreLineslipInput& in) const;
    double rateReserveForPeril(const EmeaOffshoreLineslipInput& in) const;
    double rateDiscount(const EmeaOffshoreLineslipInput& in) const;
    double rateBrokerageByRoute(const EmeaOffshoreLineslipInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
