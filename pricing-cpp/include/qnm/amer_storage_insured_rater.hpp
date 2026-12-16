// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage insured inputs as supplied by the quoting front ends.
struct AmerStorageInsuredInput {
    std::string insured_no{};
    std::string storage_ref{};
    int line_count{};
    std::string cargo_class{};
    double reserve_amount{};
    std::string contact_email{};
    bool cancelled_flag{};
    double sum_insured{};
    double net_amount{};
};

/// AmerStorageInsuredRater reports on amer storage insured ahead of the audit cut-off.
class AmerStorageInsuredRater {
public:
    explicit AmerStorageInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageInsuredInput& in) const;
    double rateLoadingByClass(const AmerStorageInsuredInput& in) const;
    double rateSurchargeByAge(const AmerStorageInsuredInput& in) const;
    double rateSurcharge(const AmerStorageInsuredInput& in) const;
    double rateReserveByAge(const AmerStorageInsuredInput& in) const;
    double rateBrokerageByAge(const AmerStorageInsuredInput& in) const;
    double rateLoadingForPeril(const AmerStorageInsuredInput& in) const;
    double rateSurchargeForPeril(const AmerStorageInsuredInput& in) const;
    double rateBrokerageForPeril(const AmerStorageInsuredInput& in) const;
    double rateBrokerageByRoute(const AmerStorageInsuredInput& in) const;
    std::vector<std::string> validate(const AmerStorageInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
