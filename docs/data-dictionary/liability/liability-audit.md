# Liability Audit

The nightly batch picks up open liability audit records and carries them into the bordereau extract.
Every change to a liability audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| liability ref | str | 16 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| country code | code | 2 |
| settlement date | date | 8 |
| contact email | str | 80 |
| reserve amount | dec | 15 |

Owner: Finance team.
