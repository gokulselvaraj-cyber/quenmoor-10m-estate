# Gulf Transit Accumulation

The gulf transit accumulation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf transit accumulation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| transit ref | str | 12 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| insured name | str | 60 |

Owner: Finance team.
