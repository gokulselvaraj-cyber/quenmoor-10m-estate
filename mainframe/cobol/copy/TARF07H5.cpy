      * ==================================================================
      * COPYBOOK : TARF07H5 - IBERIA1FLEET TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARF07H5.
           05  TARF-REC-TYPE        PIC X(2).
           05  TARF-TARIFF-NO             PIC X(12).
           05  TARF-FLEET-REF             PIC X(10).
           05  TARF-BROKER-REF            PIC X(14).
           05  TARF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARF-LIEN-FLAG             PIC X.
           05  TARF-SETTLEMENT-DATE       PIC 9(8).
           05  TARF-SETTLEMENT-DATE-R REDEFINES TARF-SETTLEMENT-DATE.
               10  TARF-YYYY  PIC 9(4).
               10  TARF-MM    PIC 99.
               10  TARF-DD    PIC 99.
           05  TARF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TARF-CURRENCY-CODE         PIC X(3).
           05  TARF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TARF-UPDATED-TS            PIC X(26).
           05  TARF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARF-FILLER          PIC X(33).
