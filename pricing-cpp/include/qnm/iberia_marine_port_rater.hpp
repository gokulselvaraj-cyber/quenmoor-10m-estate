// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine port inputs as supplied by the quoting front ends.
struct IberiaMarinePortInput {
    std::string port_no{};
    std::string marine_ref{};
    double net_amount{};
    bool cancelled_flag{};
    std::string country_code{};
    double tax_amount{};
    bool approved_flag{};
    std::string expiry_date{};
    std::string port_of_discharge{};
    bool lien_flag{};
    std::string peril_code{};
    int line_count{};
    std::string contact_email{};
};

/// IberiaMarinePortRater validates iberia marine port for the claims handler queue.
class IberiaMarinePortRater {
public:
    explicit IberiaMarinePortRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarinePortInput& in) const;
    double rateDiscountByRoute(const IberiaMarinePortInput& in) const;
    double rateLoading(const IberiaMarinePortInput& in) const;
    double rateSurchargeByClass(const IberiaMarinePortInput& in) const;
    double rateDiscountForTerm(const IberiaMarinePortInput& in) const;
    double rateBrokerage(const IberiaMarinePortInput& in) const;
    double rateBrokerageByRoute(const IberiaMarinePortInput& in) const;
    double rateExcessByClass(const IberiaMarinePortInput& in) const;
    double rateDiscountByAge(const IberiaMarinePortInput& in) const;
    std::vector<std::string> validate(const IberiaMarinePortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
