// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet warranty inputs as supplied by the quoting front ends.
struct NordicFleetWarrantyInput {
    std::string warranty_no{};
    std::string fleet_ref{};
    int quantity{};
    std::string treaty_ref{};
    bool lien_flag{};
    std::string voyage_ref{};
    std::string expiry_date{};
    std::string remarks{};
    std::string broker_ref{};
};

/// NordicFleetWarrantyRater enriches nordic fleet warranty for the monthly bordereau.
class NordicFleetWarrantyRater {
public:
    explicit NordicFleetWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetWarrantyInput& in) const;
    double rateLevyByRoute(const NordicFleetWarrantyInput& in) const;
    double rateCommissionByAge(const NordicFleetWarrantyInput& in) const;
    double rateDiscountForTerm(const NordicFleetWarrantyInput& in) const;
    double rateBrokerageByClass(const NordicFleetWarrantyInput& in) const;
    double rateDiscount(const NordicFleetWarrantyInput& in) const;
    double rateReserveForPeril(const NordicFleetWarrantyInput& in) const;
    double rateExcess(const NordicFleetWarrantyInput& in) const;
    double rateLoadingByRoute(const NordicFleetWarrantyInput& in) const;
    std::vector<std::string> validate(const NordicFleetWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
