// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland container inputs as supplied by the quoting front ends.
struct EmeaInlandContainerInput {
    std::string container_no{};
    std::string inland_ref{};
    int line_count{};
    std::string peril_code{};
    double net_amount{};
    double gross_amount{};
    std::string remarks{};
    double deductible_amount{};
    int quantity{};
    std::string settlement_date{};
    bool cancelled_flag{};
    std::string cargo_class{};
    double rate_pct{};
    double tax_amount{};
};

/// EmeaInlandContainerRater allocates emea inland container when the vessel changes flag.
class EmeaInlandContainerRater {
public:
    explicit EmeaInlandContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandContainerInput& in) const;
    double rateLevyForPeril(const EmeaInlandContainerInput& in) const;
    double rateExcessByRoute(const EmeaInlandContainerInput& in) const;
    double rateReserveByClass(const EmeaInlandContainerInput& in) const;
    double rateDiscountForPeril(const EmeaInlandContainerInput& in) const;
    double rateBrokerageByClass(const EmeaInlandContainerInput& in) const;
    std::vector<std::string> validate(const EmeaInlandContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
