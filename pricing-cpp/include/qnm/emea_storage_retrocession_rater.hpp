// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage retrocession inputs as supplied by the quoting front ends.
struct EmeaStorageRetrocessionInput {
    std::string retrocession_no{};
    std::string storage_ref{};
    std::string status_code{};
    std::string settlement_date{};
    std::string remarks{};
    std::string surveyor_ref{};
    bool approved_flag{};
    std::string contact_email{};
    std::string voyage_ref{};
    std::string created_by{};
    std::string treaty_ref{};
    std::string cargo_class{};
    double exposure_amount{};
};

/// EmeaStorageRetrocessionRater reconciles emea storage retrocession for the monthly bordereau.
class EmeaStorageRetrocessionRater {
public:
    explicit EmeaStorageRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageRetrocessionInput& in) const;
    double rateBrokerage(const EmeaStorageRetrocessionInput& in) const;
    double rateReserveForPeril(const EmeaStorageRetrocessionInput& in) const;
    double rateCommission(const EmeaStorageRetrocessionInput& in) const;
    double rateCommissionForTerm(const EmeaStorageRetrocessionInput& in) const;
    double rateDiscount(const EmeaStorageRetrocessionInput& in) const;
    double rateCommissionByClass(const EmeaStorageRetrocessionInput& in) const;
    double rateSurchargeForPeril(const EmeaStorageRetrocessionInput& in) const;
    double rateSurchargeForTerm(const EmeaStorageRetrocessionInput& in) const;
    double rateReserve(const EmeaStorageRetrocessionInput& in) const;
    double rateLevyByClass(const EmeaStorageRetrocessionInput& in) const;
    double rateBrokerageForTerm(const EmeaStorageRetrocessionInput& in) const;
    double rateLoadingByRoute(const EmeaStorageRetrocessionInput& in) const;
    double rateBrokerageByRoute(const EmeaStorageRetrocessionInput& in) const;
    double rateDiscountByRoute(const EmeaStorageRetrocessionInput& in) const;
    std::vector<std::string> validate(const EmeaStorageRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
