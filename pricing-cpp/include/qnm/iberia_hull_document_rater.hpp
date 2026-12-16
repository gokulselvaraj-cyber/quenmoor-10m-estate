// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull document inputs as supplied by the quoting front ends.
struct IberiaHullDocumentInput {
    std::string document_no{};
    std::string hull_ref{};
    std::string created_ts{};
    std::string expiry_date{};
    bool approved_flag{};
    std::string port_of_discharge{};
    double tax_amount{};
    std::string voyage_ref{};
    std::string remarks{};
    std::string insured_name{};
    std::string contact_email{};
    std::string treaty_ref{};
};

/// IberiaHullDocumentRater re-rates iberia hull document when the vessel changes flag.
class IberiaHullDocumentRater {
public:
    explicit IberiaHullDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullDocumentInput& in) const;
    double rateDiscountByAge(const IberiaHullDocumentInput& in) const;
    double rateDiscount(const IberiaHullDocumentInput& in) const;
    double rateCommissionByClass(const IberiaHullDocumentInput& in) const;
    double rateReserve(const IberiaHullDocumentInput& in) const;
    double rateBrokerageByAge(const IberiaHullDocumentInput& in) const;
    double rateLoadingByRoute(const IberiaHullDocumentInput& in) const;
    double rateCommissionForPeril(const IberiaHullDocumentInput& in) const;
    std::vector<std::string> validate(const IberiaHullDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
