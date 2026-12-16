# Apac1Transit Peril

Underwriting authority limits apply to the apac1transit peril; amounts above the limit go to a referral queue.
The nightly batch picks up open apac1transit peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| transit ref | str | 16 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| contact email | str | 80 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
