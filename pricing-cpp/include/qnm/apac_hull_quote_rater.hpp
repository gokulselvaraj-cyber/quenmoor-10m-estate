// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull quote inputs as supplied by the quoting front ends.
struct ApacHullQuoteInput {
    std::string quote_no{};
    std::string hull_ref{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
    std::string cargo_class{};
    int container_count{};
    std::string created_ts{};
    int line_count{};
    std::string effective_date{};
    double tax_amount{};
};

/// ApacHullQuoteRater reconciles apac hull quote once the treaty year rolls over.
class ApacHullQuoteRater {
public:
    explicit ApacHullQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullQuoteInput& in) const;
    double rateReserveForPeril(const ApacHullQuoteInput& in) const;
    double rateReserve(const ApacHullQuoteInput& in) const;
    double rateDiscountForPeril(const ApacHullQuoteInput& in) const;
    double rateDiscount(const ApacHullQuoteInput& in) const;
    double rateExcessByClass(const ApacHullQuoteInput& in) const;
    double rateLevyByAge(const ApacHullQuoteInput& in) const;
    std::vector<std::string> validate(const ApacHullQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
