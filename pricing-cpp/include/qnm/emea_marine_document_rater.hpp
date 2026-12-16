// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine document inputs as supplied by the quoting front ends.
struct EmeaMarineDocumentInput {
    std::string document_no{};
    std::string marine_ref{};
    std::string updated_ts{};
    bool lien_flag{};
    std::string cargo_class{};
    int quantity{};
    std::string settlement_date{};
    int container_count{};
    bool approved_flag{};
    double net_amount{};
    std::string insured_name{};
    int priority{};
};

/// EmeaMarineDocumentRater extracts emea marine document so finance can reconcile.
class EmeaMarineDocumentRater {
public:
    explicit EmeaMarineDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineDocumentInput& in) const;
    double rateCommissionByClass(const EmeaMarineDocumentInput& in) const;
    double rateExcessForPeril(const EmeaMarineDocumentInput& in) const;
    double rateDiscountByRoute(const EmeaMarineDocumentInput& in) const;
    double rateReserveByClass(const EmeaMarineDocumentInput& in) const;
    double rateDiscountByClass(const EmeaMarineDocumentInput& in) const;
    double rateLoading(const EmeaMarineDocumentInput& in) const;
    std::vector<std::string> validate(const EmeaMarineDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
