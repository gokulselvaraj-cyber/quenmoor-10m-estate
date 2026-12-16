# Baltic Inland Hold

Underwriting authority limits apply to the baltic inland hold; amounts above the limit go to a referral queue.
The baltic inland hold is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| inland ref | str | 16 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| net amount | dec | 15 |

Owner: Finance team.
