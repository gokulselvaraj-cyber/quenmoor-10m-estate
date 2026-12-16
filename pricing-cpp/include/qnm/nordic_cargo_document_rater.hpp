// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo document inputs as supplied by the quoting front ends.
struct NordicCargoDocumentInput {
    std::string document_no{};
    std::string cargo_ref{};
    double net_amount{};
    std::string created_ts{};
    std::string voyage_ref{};
    double deductible_amount{};
    bool cancelled_flag{};
    bool approved_flag{};
    double reserve_amount{};
    double sum_insured{};
    int line_count{};
    std::string country_code{};
    std::string vessel_name{};
};

/// NordicCargoDocumentRater allocates nordic cargo document for the monthly bordereau.
class NordicCargoDocumentRater {
public:
    explicit NordicCargoDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoDocumentInput& in) const;
    double rateCommissionForPeril(const NordicCargoDocumentInput& in) const;
    double rateExcessByClass(const NordicCargoDocumentInput& in) const;
    double rateCommission(const NordicCargoDocumentInput& in) const;
    double rateBrokerageByClass(const NordicCargoDocumentInput& in) const;
    double rateDiscount(const NordicCargoDocumentInput& in) const;
    double rateLoadingByClass(const NordicCargoDocumentInput& in) const;
    double rateSurchargeForPeril(const NordicCargoDocumentInput& in) const;
    double rateDiscountByClass(const NordicCargoDocumentInput& in) const;
    double rateLevyForPeril(const NordicCargoDocumentInput& in) const;
    double rateLoading(const NordicCargoDocumentInput& in) const;
    std::vector<std::string> validate(const NordicCargoDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
