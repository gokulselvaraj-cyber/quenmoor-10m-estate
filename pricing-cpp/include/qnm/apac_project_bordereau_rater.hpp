// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project bordereau inputs as supplied by the quoting front ends.
struct ApacProjectBordereauInput {
    std::string bordereau_no{};
    std::string project_ref{};
    bool lien_flag{};
    std::string expiry_date{};
    std::string country_code{};
    std::string created_ts{};
    int priority{};
    double net_amount{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    int container_count{};
    std::string peril_code{};
    double tax_amount{};
};

/// ApacProjectBordereauRater posts apac project bordereau for the claims handler queue.
class ApacProjectBordereauRater {
public:
    explicit ApacProjectBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectBordereauInput& in) const;
    double rateExcessByRoute(const ApacProjectBordereauInput& in) const;
    double rateSurcharge(const ApacProjectBordereauInput& in) const;
    double rateBrokerageForTerm(const ApacProjectBordereauInput& in) const;
    double rateSurchargeForPeril(const ApacProjectBordereauInput& in) const;
    double rateExcessByClass(const ApacProjectBordereauInput& in) const;
    double rateExcessForTerm(const ApacProjectBordereauInput& in) const;
    double rateReserveByClass(const ApacProjectBordereauInput& in) const;
    double rateCommissionByRoute(const ApacProjectBordereauInput& in) const;
    double rateLevyByRoute(const ApacProjectBordereauInput& in) const;
    double rateCommissionByClass(const ApacProjectBordereauInput& in) const;
    std::vector<std::string> validate(const ApacProjectBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
