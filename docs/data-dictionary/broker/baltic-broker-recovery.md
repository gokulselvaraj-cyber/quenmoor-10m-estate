# Baltic Broker Recovery

The nightly batch picks up open baltic broker recovery records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic broker recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| broker ref | str | 16 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| quantity | int | 9 |
| contact email | str | 80 |
| created ts | ts | 26 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| container count | int | 5 |
| remarks | str | 120 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
