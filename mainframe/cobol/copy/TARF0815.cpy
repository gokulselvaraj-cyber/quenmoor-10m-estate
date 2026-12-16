      * ==================================================================
      * COPYBOOK : TARF0815 - GULF1FLEET TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARF0815.
           05  TARF-REC-TYPE        PIC X(2).
           05  TARF-TARIFF-NO             PIC X(12).
           05  TARF-FLEET-REF             PIC X(12).
           05  TARF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TARF-VOYAGE-REF            PIC X(16).
           05  TARF-APPROVED-FLAG         PIC X.
           05  TARF-SETTLEMENT-DATE       PIC 9(8).
           05  TARF-SETTLEMENT-DATE-R REDEFINES TARF-SETTLEMENT-DATE.
               10  TARF-YYYY  PIC 9(4).
               10  TARF-MM    PIC 99.
               10  TARF-DD    PIC 99.
           05  TARF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TARF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TARF-PERIL-CODE            PIC X(4).
           05  TARF-CREATED-BY            PIC X(12).
           05  TARF-UPDATED-TS            PIC X(26).
           05  TARF-FILLER          PIC X(33).
