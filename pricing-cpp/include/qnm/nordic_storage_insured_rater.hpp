// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage insured inputs as supplied by the quoting front ends.
struct NordicStorageInsuredInput {
    std::string insured_no{};
    std::string storage_ref{};
    std::string cargo_class{};
    std::string country_code{};
    std::string treaty_ref{};
    bool cancelled_flag{};
    std::string created_by{};
    std::string contact_email{};
    double gross_weight_kg{};
    std::string peril_code{};
    double tax_amount{};
};

/// NordicStorageInsuredRater flags nordic storage insured for the monthly bordereau.
class NordicStorageInsuredRater {
public:
    explicit NordicStorageInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageInsuredInput& in) const;
    double rateReserveByClass(const NordicStorageInsuredInput& in) const;
    double rateCommissionByRoute(const NordicStorageInsuredInput& in) const;
    double rateDiscountByClass(const NordicStorageInsuredInput& in) const;
    double rateLevyByAge(const NordicStorageInsuredInput& in) const;
    double rateExcessByRoute(const NordicStorageInsuredInput& in) const;
    double rateBrokerageByRoute(const NordicStorageInsuredInput& in) const;
    double rateReserveForTerm(const NordicStorageInsuredInput& in) const;
    double rateLoadingByAge(const NordicStorageInsuredInput& in) const;
    double rateCommission(const NordicStorageInsuredInput& in) const;
    double rateSurcharge(const NordicStorageInsuredInput& in) const;
    double rateLoading(const NordicStorageInsuredInput& in) const;
    std::vector<std::string> validate(const NordicStorageInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
