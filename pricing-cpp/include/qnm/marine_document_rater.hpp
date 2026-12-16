// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine document inputs as supplied by the quoting front ends.
struct MarineDocumentInput {
    std::string document_no{};
    std::string marine_ref{};
    std::string contact_email{};
    double gross_weight_kg{};
    std::string cargo_class{};
    double gross_amount{};
    int container_count{};
    bool approved_flag{};
    std::string remarks{};
    std::string country_code{};
    std::string expiry_date{};
};

/// MarineDocumentRater re-rates marine document so finance can reconcile.
class MarineDocumentRater {
public:
    explicit MarineDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineDocumentInput& in) const;
    double rateBrokerageForPeril(const MarineDocumentInput& in) const;
    double rateReserveByAge(const MarineDocumentInput& in) const;
    double rateCommissionByAge(const MarineDocumentInput& in) const;
    double rateCommissionForPeril(const MarineDocumentInput& in) const;
    double rateBrokerageByClass(const MarineDocumentInput& in) const;
    double rateCommissionForTerm(const MarineDocumentInput& in) const;
    double rateLevyByClass(const MarineDocumentInput& in) const;
    double rateBrokerageByAge(const MarineDocumentInput& in) const;
    double rateExcessByRoute(const MarineDocumentInput& in) const;
    double rateLoadingByClass(const MarineDocumentInput& in) const;
    double rateExcessByClass(const MarineDocumentInput& in) const;
    std::vector<std::string> validate(const MarineDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
