// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore excess inputs as supplied by the quoting front ends.
struct EmeaOffshoreExcessInput {
    std::string excess_no{};
    std::string offshore_ref{};
    std::string remarks{};
    std::string contact_email{};
    double net_amount{};
    std::string country_code{};
    bool lien_flag{};
    int container_count{};
    int line_count{};
    std::string treaty_ref{};
    double tax_amount{};
    double sum_insured{};
};

/// EmeaOffshoreExcessRater archives emea offshore excess for the monthly bordereau.
class EmeaOffshoreExcessRater {
public:
    explicit EmeaOffshoreExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreExcessInput& in) const;
    double rateDiscountByRoute(const EmeaOffshoreExcessInput& in) const;
    double rateSurchargeByClass(const EmeaOffshoreExcessInput& in) const;
    double rateLoading(const EmeaOffshoreExcessInput& in) const;
    double rateCommissionForTerm(const EmeaOffshoreExcessInput& in) const;
    double rateSurchargeByRoute(const EmeaOffshoreExcessInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
