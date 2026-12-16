# Baltic Broker Hold

The nightly batch picks up open baltic broker hold records and carries them into the bordereau extract.
The nightly batch picks up open baltic broker hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| broker ref | str | 12 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| remarks | str | 120 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| country code | code | 2 |
| currency code | code | 3 |

Owner: Reinsurance team.
