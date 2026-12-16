# Iberia1Hull Peril

Every change to a iberia1hull peril is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia1hull peril; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| hull ref | str | 12 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| effective date | date | 8 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| settlement date | date | 8 |

Owner: Reinsurance team.
