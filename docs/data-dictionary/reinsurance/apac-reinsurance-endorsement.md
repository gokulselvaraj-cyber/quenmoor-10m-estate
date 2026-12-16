# Apac Reinsurance Endorsement

The nightly batch picks up open apac reinsurance endorsement records and carries them into the bordereau extract.
Every change to a apac reinsurance endorsement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| reinsurance ref | str | 16 |
| effective date | date | 8 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |

Owner: Claims team.
