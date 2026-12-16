# Gulf1Broker Certificate

Finance reconciles the gulf1broker certificate totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf1broker certificate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| broker ref | str | 10 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |

Owner: Claims team.
