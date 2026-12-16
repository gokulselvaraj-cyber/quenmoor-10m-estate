# Gulf Fleet Coverage

The nightly batch picks up open gulf fleet coverage records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf fleet coverage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| fleet ref | str | 16 |
| created by | str | 12 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| container count | int | 5 |
| country code | code | 2 |

Owner: Underwriting team.
