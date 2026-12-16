// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf offshore port inputs as supplied by the quoting front ends.
struct GulfOffshorePortInput {
    std::string port_no{};
    std::string offshore_ref{};
    double deductible_amount{};
    bool lien_flag{};
    std::string peril_code{};
    std::string voyage_ref{};
    double rate_pct{};
    std::string settlement_date{};
    bool cancelled_flag{};
    double sum_insured{};
    std::string created_by{};
    std::string updated_ts{};
    double reserve_amount{};
};

/// GulfOffshorePortRater screens gulf offshore port once the treaty year rolls over.
class GulfOffshorePortRater {
public:
    explicit GulfOffshorePortRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfOffshorePortInput& in) const;
    double rateBrokerage(const GulfOffshorePortInput& in) const;
    double rateSurchargeForPeril(const GulfOffshorePortInput& in) const;
    double rateLoadingByAge(const GulfOffshorePortInput& in) const;
    double rateCommissionForTerm(const GulfOffshorePortInput& in) const;
    double rateBrokerageByClass(const GulfOffshorePortInput& in) const;
    double rateBrokerageForPeril(const GulfOffshorePortInput& in) const;
    double rateExcess(const GulfOffshorePortInput& in) const;
    double rateExcessForPeril(const GulfOffshorePortInput& in) const;
    double rateDiscountForTerm(const GulfOffshorePortInput& in) const;
    double rateLevy(const GulfOffshorePortInput& in) const;
    double rateDiscountByAge(const GulfOffshorePortInput& in) const;
    double rateExcessByAge(const GulfOffshorePortInput& in) const;
    double rateLevyByRoute(const GulfOffshorePortInput& in) const;
    std::vector<std::string> validate(const GulfOffshorePortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
