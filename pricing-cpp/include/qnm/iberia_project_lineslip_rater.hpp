// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project lineslip inputs as supplied by the quoting front ends.
struct IberiaProjectLineslipInput {
    std::string lineslip_no{};
    std::string project_ref{};
    double net_amount{};
    std::string status_code{};
    std::string remarks{};
    bool cancelled_flag{};
    bool approved_flag{};
    double reserve_amount{};
    std::string peril_code{};
    std::string created_ts{};
    std::string contact_email{};
    std::string expiry_date{};
};

/// IberiaProjectLineslipRater approves iberia project lineslip before it reaches the ledger.
class IberiaProjectLineslipRater {
public:
    explicit IberiaProjectLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectLineslipInput& in) const;
    double rateBrokerageByClass(const IberiaProjectLineslipInput& in) const;
    double rateBrokerageByAge(const IberiaProjectLineslipInput& in) const;
    double rateCommissionByAge(const IberiaProjectLineslipInput& in) const;
    double rateLoadingForPeril(const IberiaProjectLineslipInput& in) const;
    double rateBrokerage(const IberiaProjectLineslipInput& in) const;
    double rateSurchargeByClass(const IberiaProjectLineslipInput& in) const;
    double rateDiscountByClass(const IberiaProjectLineslipInput& in) const;
    double rateLoading(const IberiaProjectLineslipInput& in) const;
    std::vector<std::string> validate(const IberiaProjectLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
