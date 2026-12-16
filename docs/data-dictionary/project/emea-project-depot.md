# Emea Project Depot

Underwriting authority limits apply to the emea project depot; amounts above the limit go to a referral queue.
The nightly batch picks up open emea project depot records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| project ref | str | 12 |
| settlement date | date | 8 |
| status code | code | 3 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
