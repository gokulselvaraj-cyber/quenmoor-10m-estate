// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project peril inputs as supplied by the quoting front ends.
struct ApacProjectPerilInput {
    std::string peril_no{};
    std::string project_ref{};
    bool approved_flag{};
    std::string country_code{};
    std::string surveyor_ref{};
    std::string insured_name{};
    std::string created_by{};
    std::string contact_email{};
    std::string port_of_loading{};
    int line_count{};
    std::string effective_date{};
    std::string expiry_date{};
    std::string cargo_class{};
};

/// ApacProjectPerilRater reverses apac project peril ahead of the audit cut-off.
class ApacProjectPerilRater {
public:
    explicit ApacProjectPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectPerilInput& in) const;
    double rateLevyByAge(const ApacProjectPerilInput& in) const;
    double rateBrokerageByRoute(const ApacProjectPerilInput& in) const;
    double rateExcessForTerm(const ApacProjectPerilInput& in) const;
    double rateDiscountByRoute(const ApacProjectPerilInput& in) const;
    double rateDiscountByClass(const ApacProjectPerilInput& in) const;
    double rateLevyByClass(const ApacProjectPerilInput& in) const;
    double rateSurchargeByAge(const ApacProjectPerilInput& in) const;
    double rateSurchargeForTerm(const ApacProjectPerilInput& in) const;
    double rateLoadingByRoute(const ApacProjectPerilInput& in) const;
    std::vector<std::string> validate(const ApacProjectPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
