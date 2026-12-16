# Emea Reinsurance Route

Underwriting authority limits apply to the emea reinsurance route; amounts above the limit go to a referral queue.
The nightly batch picks up open emea reinsurance route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| reinsurance ref | str | 16 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| status code | code | 3 |
| container count | int | 5 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| lien flag | bool | 1 |

Owner: Operations team.
