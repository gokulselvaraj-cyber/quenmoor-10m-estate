// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland container inputs as supplied by the quoting front ends.
struct IberiaInlandContainerInput {
    std::string container_no{};
    std::string inland_ref{};
    std::string country_code{};
    std::string updated_ts{};
    std::string effective_date{};
    double net_amount{};
    std::string contact_email{};
    int quantity{};
    std::string created_by{};
    std::string status_code{};
};

/// IberiaInlandContainerRater reports on iberia inland container so finance can reconcile.
class IberiaInlandContainerRater {
public:
    explicit IberiaInlandContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandContainerInput& in) const;
    double rateCommissionForTerm(const IberiaInlandContainerInput& in) const;
    double rateBrokerage(const IberiaInlandContainerInput& in) const;
    double rateDiscount(const IberiaInlandContainerInput& in) const;
    double rateDiscountByRoute(const IberiaInlandContainerInput& in) const;
    std::vector<std::string> validate(const IberiaInlandContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
