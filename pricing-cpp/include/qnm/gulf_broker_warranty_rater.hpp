// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf broker warranty inputs as supplied by the quoting front ends.
struct GulfBrokerWarrantyInput {
    std::string warranty_no{};
    std::string broker_ref{};
    std::string expiry_date{};
    int priority{};
    int line_count{};
    std::string contact_email{};
    int container_count{};
    bool lien_flag{};
    bool cancelled_flag{};
    std::string effective_date{};
    std::string created_ts{};
    std::string remarks{};
    std::string insured_name{};
    int quantity{};
};

/// GulfBrokerWarrantyRater archives gulf broker warranty for the monthly bordereau.
class GulfBrokerWarrantyRater {
public:
    explicit GulfBrokerWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfBrokerWarrantyInput& in) const;
    double rateLevyForPeril(const GulfBrokerWarrantyInput& in) const;
    double rateLoadingByRoute(const GulfBrokerWarrantyInput& in) const;
    double rateDiscountByAge(const GulfBrokerWarrantyInput& in) const;
    double rateLoadingByAge(const GulfBrokerWarrantyInput& in) const;
    double rateSurchargeByClass(const GulfBrokerWarrantyInput& in) const;
    double rateExcessForPeril(const GulfBrokerWarrantyInput& in) const;
    double rateExcessForTerm(const GulfBrokerWarrantyInput& in) const;
    double rateExcessByRoute(const GulfBrokerWarrantyInput& in) const;
    std::vector<std::string> validate(const GulfBrokerWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
