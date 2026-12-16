# Baltic Inland Tariff

Underwriting authority limits apply to the baltic inland tariff; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic inland tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| inland ref | str | 10 |
| quantity | int | 9 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| priority | int | 3 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| created by | str | 12 |
| country code | code | 2 |

Owner: Claims team.
