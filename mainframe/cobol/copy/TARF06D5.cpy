      * ==================================================================
      * COPYBOOK : TARF06D5 - AMER1FLEET TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARF06D5.
           05  TARF-REC-TYPE        PIC X(2).
           05  TARF-TARIFF-NO             PIC X(12).
           05  TARF-FLEET-REF             PIC X(12).
           05  TARF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TARF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TARF-PERIL-CODE            PIC X(4).
           05  TARF-QUANTITY              PIC S9(9) COMP.
           05  TARF-REMARKS               PIC X(120).
           05  TARF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARF-CREATED-TS            PIC X(26).
           05  TARF-PORT-OF-LOADING       PIC X(5).
           05  TARF-FILLER          PIC X(33).
