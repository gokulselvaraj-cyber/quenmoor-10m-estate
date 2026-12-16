// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf liability port inputs as supplied by the quoting front ends.
struct GulfLiabilityPortInput {
    std::string port_no{};
    std::string liability_ref{};
    bool cancelled_flag{};
    int line_count{};
    std::string country_code{};
    bool lien_flag{};
    double gross_amount{};
    int container_count{};
    double reserve_amount{};
};

/// GulfLiabilityPortRater re-rates gulf liability port once the treaty year rolls over.
class GulfLiabilityPortRater {
public:
    explicit GulfLiabilityPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfLiabilityPortInput& in) const;
    double rateBrokerage(const GulfLiabilityPortInput& in) const;
    double rateCommissionByRoute(const GulfLiabilityPortInput& in) const;
    double rateExcessByClass(const GulfLiabilityPortInput& in) const;
    double rateLoadingForTerm(const GulfLiabilityPortInput& in) const;
    double rateLoadingByClass(const GulfLiabilityPortInput& in) const;
    double rateReserveByAge(const GulfLiabilityPortInput& in) const;
    double rateLoadingByAge(const GulfLiabilityPortInput& in) const;
    double rateDiscountByClass(const GulfLiabilityPortInput& in) const;
    double rateReserveForPeril(const GulfLiabilityPortInput& in) const;
    double rateSurchargeByRoute(const GulfLiabilityPortInput& in) const;
    double rateBrokerageByRoute(const GulfLiabilityPortInput& in) const;
    std::vector<std::string> validate(const GulfLiabilityPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
