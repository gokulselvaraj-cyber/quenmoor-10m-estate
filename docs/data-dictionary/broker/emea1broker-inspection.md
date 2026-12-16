# Emea1Broker Inspection

Every change to a emea1broker inspection is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea1broker inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| broker ref | str | 16 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| country code | code | 2 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| container count | int | 5 |

Owner: Claims team.
