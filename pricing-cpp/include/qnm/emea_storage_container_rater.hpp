// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage container inputs as supplied by the quoting front ends.
struct EmeaStorageContainerInput {
    std::string container_no{};
    std::string storage_ref{};
    int line_count{};
    bool approved_flag{};
    bool lien_flag{};
    int priority{};
    std::string vessel_name{};
    std::string cargo_class{};
    double net_amount{};
    std::string surveyor_ref{};
    std::string peril_code{};
    std::string effective_date{};
    std::string remarks{};
    double tax_amount{};
};

/// EmeaStorageContainerRater re-rates emea storage container after the broker amends the slip.
class EmeaStorageContainerRater {
public:
    explicit EmeaStorageContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageContainerInput& in) const;
    double rateLevyForTerm(const EmeaStorageContainerInput& in) const;
    double rateLoadingForPeril(const EmeaStorageContainerInput& in) const;
    double rateReserveForTerm(const EmeaStorageContainerInput& in) const;
    double rateLoadingForTerm(const EmeaStorageContainerInput& in) const;
    double rateCommissionByClass(const EmeaStorageContainerInput& in) const;
    double rateCommission(const EmeaStorageContainerInput& in) const;
    double rateExcessByClass(const EmeaStorageContainerInput& in) const;
    double rateBrokerageForPeril(const EmeaStorageContainerInput& in) const;
    double rateBrokerageByRoute(const EmeaStorageContainerInput& in) const;
    double rateExcessForTerm(const EmeaStorageContainerInput& in) const;
    double rateLevyByAge(const EmeaStorageContainerInput& in) const;
    double rateExcessByRoute(const EmeaStorageContainerInput& in) const;
    std::vector<std::string> validate(const EmeaStorageContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
