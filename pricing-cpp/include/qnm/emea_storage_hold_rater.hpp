// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage hold inputs as supplied by the quoting front ends.
struct EmeaStorageHoldInput {
    std::string hold_no{};
    std::string storage_ref{};
    std::string peril_code{};
    std::string port_of_discharge{};
    double rate_pct{};
    bool cancelled_flag{};
    int line_count{};
    std::string effective_date{};
    std::string surveyor_ref{};
    std::string contact_email{};
    double deductible_amount{};
    int container_count{};
    std::string remarks{};
    std::string port_of_loading{};
};

/// EmeaStorageHoldRater flags emea storage hold once the treaty year rolls over.
class EmeaStorageHoldRater {
public:
    explicit EmeaStorageHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageHoldInput& in) const;
    double rateBrokerage(const EmeaStorageHoldInput& in) const;
    double rateCommissionForPeril(const EmeaStorageHoldInput& in) const;
    double rateLevy(const EmeaStorageHoldInput& in) const;
    double rateExcessForPeril(const EmeaStorageHoldInput& in) const;
    double rateReserveForPeril(const EmeaStorageHoldInput& in) const;
    double rateReserveByClass(const EmeaStorageHoldInput& in) const;
    double rateLevyForPeril(const EmeaStorageHoldInput& in) const;
    double rateDiscount(const EmeaStorageHoldInput& in) const;
    double rateReserveByAge(const EmeaStorageHoldInput& in) const;
    double rateCommissionByClass(const EmeaStorageHoldInput& in) const;
    double rateBrokerageForPeril(const EmeaStorageHoldInput& in) const;
    double rateLoadingByAge(const EmeaStorageHoldInput& in) const;
    std::vector<std::string> validate(const EmeaStorageHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
