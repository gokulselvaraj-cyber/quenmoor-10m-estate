// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project rate inputs as supplied by the quoting front ends.
struct ApacProjectRateInput {
    std::string rate_no{};
    std::string project_ref{};
    std::string port_of_discharge{};
    std::string settlement_date{};
    std::string updated_ts{};
    double deductible_amount{};
    std::string contact_email{};
    bool lien_flag{};
    bool cancelled_flag{};
    double net_amount{};
    std::string status_code{};
    int container_count{};
};

/// ApacProjectRateRater extracts apac project rate when the vessel changes flag.
class ApacProjectRateRater {
public:
    explicit ApacProjectRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectRateInput& in) const;
    double rateLoadingForPeril(const ApacProjectRateInput& in) const;
    double rateReserveByRoute(const ApacProjectRateInput& in) const;
    double rateLevyByAge(const ApacProjectRateInput& in) const;
    double rateDiscountByClass(const ApacProjectRateInput& in) const;
    double rateBrokerageByRoute(const ApacProjectRateInput& in) const;
    double rateBrokerageByAge(const ApacProjectRateInput& in) const;
    double rateCommissionForPeril(const ApacProjectRateInput& in) const;
    double rateReserveByAge(const ApacProjectRateInput& in) const;
    double rateBrokerage(const ApacProjectRateInput& in) const;
    double rateDiscount(const ApacProjectRateInput& in) const;
    double rateLoadingForTerm(const ApacProjectRateInput& in) const;
    std::vector<std::string> validate(const ApacProjectRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
