# Emea1Broker Depot

Underwriting authority limits apply to the emea1broker depot; amounts above the limit go to a referral queue.
The nightly batch picks up open emea1broker depot records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| broker ref | str | 10 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| priority | int | 3 |
| vessel name | str | 40 |
| quantity | int | 9 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |

Owner: Finance team.
