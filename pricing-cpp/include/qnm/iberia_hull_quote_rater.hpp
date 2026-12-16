// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull quote inputs as supplied by the quoting front ends.
struct IberiaHullQuoteInput {
    std::string quote_no{};
    std::string hull_ref{};
    double net_amount{};
    std::string port_of_loading{};
    double gross_amount{};
    bool lien_flag{};
    std::string contact_email{};
    double sum_insured{};
    double tax_amount{};
    int line_count{};
    int container_count{};
    std::string created_by{};
};

/// IberiaHullQuoteRater flags iberia hull quote after the broker amends the slip.
class IberiaHullQuoteRater {
public:
    explicit IberiaHullQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullQuoteInput& in) const;
    double rateDiscountForPeril(const IberiaHullQuoteInput& in) const;
    double rateLoadingByClass(const IberiaHullQuoteInput& in) const;
    double rateCommissionByAge(const IberiaHullQuoteInput& in) const;
    double rateCommission(const IberiaHullQuoteInput& in) const;
    double rateDiscountByRoute(const IberiaHullQuoteInput& in) const;
    double rateSurchargeByRoute(const IberiaHullQuoteInput& in) const;
    std::vector<std::string> validate(const IberiaHullQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
