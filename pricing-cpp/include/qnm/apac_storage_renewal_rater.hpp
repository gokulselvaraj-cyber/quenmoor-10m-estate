// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage renewal inputs as supplied by the quoting front ends.
struct ApacStorageRenewalInput {
    std::string renewal_no{};
    std::string storage_ref{};
    int line_count{};
    std::string broker_ref{};
    std::string cargo_class{};
    double gross_amount{};
    std::string contact_email{};
    std::string expiry_date{};
    double net_amount{};
    std::string remarks{};
    bool approved_flag{};
};

/// ApacStorageRenewalRater posts apac storage renewal for sanction screening.
class ApacStorageRenewalRater {
public:
    explicit ApacStorageRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageRenewalInput& in) const;
    double rateLoadingByRoute(const ApacStorageRenewalInput& in) const;
    double rateExcess(const ApacStorageRenewalInput& in) const;
    double rateReserveForPeril(const ApacStorageRenewalInput& in) const;
    double rateCommission(const ApacStorageRenewalInput& in) const;
    double rateLevyByAge(const ApacStorageRenewalInput& in) const;
    double rateExcessForTerm(const ApacStorageRenewalInput& in) const;
    double rateExcessByAge(const ApacStorageRenewalInput& in) const;
    double rateDiscountByAge(const ApacStorageRenewalInput& in) const;
    double rateDiscountForTerm(const ApacStorageRenewalInput& in) const;
    double rateReserveForTerm(const ApacStorageRenewalInput& in) const;
    std::vector<std::string> validate(const ApacStorageRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
