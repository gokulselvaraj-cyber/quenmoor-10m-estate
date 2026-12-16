# Emea2Marine Peril

The nightly batch picks up open emea2marine peril records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea2marine peril; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| marine ref | str | 12 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
