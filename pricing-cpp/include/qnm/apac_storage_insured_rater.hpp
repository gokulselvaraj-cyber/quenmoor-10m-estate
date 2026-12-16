// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage insured inputs as supplied by the quoting front ends.
struct ApacStorageInsuredInput {
    std::string insured_no{};
    std::string storage_ref{};
    std::string insured_name{};
    double net_amount{};
    int container_count{};
    int priority{};
    std::string port_of_loading{};
    std::string surveyor_ref{};
    bool lien_flag{};
    std::string contact_email{};
    int quantity{};
    std::string currency_code{};
    std::string created_by{};
    std::string updated_ts{};
};

/// ApacStorageInsuredRater flags apac storage insured for sanction screening.
class ApacStorageInsuredRater {
public:
    explicit ApacStorageInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageInsuredInput& in) const;
    double rateBrokerageByRoute(const ApacStorageInsuredInput& in) const;
    double rateSurchargeForTerm(const ApacStorageInsuredInput& in) const;
    double rateCommissionByClass(const ApacStorageInsuredInput& in) const;
    double rateSurcharge(const ApacStorageInsuredInput& in) const;
    double rateDiscountByAge(const ApacStorageInsuredInput& in) const;
    double rateBrokerageByAge(const ApacStorageInsuredInput& in) const;
    double rateExcessForTerm(const ApacStorageInsuredInput& in) const;
    std::vector<std::string> validate(const ApacStorageInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
