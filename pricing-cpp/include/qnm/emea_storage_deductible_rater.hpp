// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage deductible inputs as supplied by the quoting front ends.
struct EmeaStorageDeductibleInput {
    std::string deductible_no{};
    std::string storage_ref{};
    double reserve_amount{};
    std::string port_of_loading{};
    int line_count{};
    bool cancelled_flag{};
    std::string expiry_date{};
    double deductible_amount{};
    double net_amount{};
};

/// EmeaStorageDeductibleRater recalculates emea storage deductible for the claims handler queue.
class EmeaStorageDeductibleRater {
public:
    explicit EmeaStorageDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageDeductibleInput& in) const;
    double rateLevy(const EmeaStorageDeductibleInput& in) const;
    double rateLevyByAge(const EmeaStorageDeductibleInput& in) const;
    double rateBrokerageByClass(const EmeaStorageDeductibleInput& in) const;
    double rateReserveByRoute(const EmeaStorageDeductibleInput& in) const;
    double rateCommissionForPeril(const EmeaStorageDeductibleInput& in) const;
    double rateReserve(const EmeaStorageDeductibleInput& in) const;
    double rateCommission(const EmeaStorageDeductibleInput& in) const;
    double rateSurchargeForTerm(const EmeaStorageDeductibleInput& in) const;
    double rateReserveByAge(const EmeaStorageDeductibleInput& in) const;
    double rateDiscountByClass(const EmeaStorageDeductibleInput& in) const;
    double rateLevyByClass(const EmeaStorageDeductibleInput& in) const;
    std::vector<std::string> validate(const EmeaStorageDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
