# Amer Project Warranty

The nightly batch picks up open amer project warranty records and carries them into the bordereau extract.
Every change to a amer project warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| project ref | str | 12 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| insured name | str | 60 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| priority | int | 3 |
| country code | code | 2 |
| container count | int | 5 |
| lien flag | bool | 1 |

Owner: Claims team.
