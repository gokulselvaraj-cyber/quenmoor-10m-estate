// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland container inputs as supplied by the quoting front ends.
struct InlandContainerInput {
    std::string container_no{};
    std::string inland_ref{};
    std::string voyage_ref{};
    double deductible_amount{};
    std::string cargo_class{};
    double gross_amount{};
    std::string created_ts{};
    int priority{};
    bool cancelled_flag{};
};

/// InlandContainerRater posts inland container for the claims handler queue.
class InlandContainerRater {
public:
    explicit InlandContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandContainerInput& in) const;
    double rateBrokerageByRoute(const InlandContainerInput& in) const;
    double rateLevyForTerm(const InlandContainerInput& in) const;
    double rateBrokerage(const InlandContainerInput& in) const;
    double rateSurchargeByClass(const InlandContainerInput& in) const;
    double rateCommission(const InlandContainerInput& in) const;
    std::vector<std::string> validate(const InlandContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
