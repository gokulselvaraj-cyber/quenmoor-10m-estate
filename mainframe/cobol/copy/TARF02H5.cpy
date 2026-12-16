      * ==================================================================
      * COPYBOOK : TARF02H5 - NORDIC FLEET TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARF02H5.
           05  TARF-REC-TYPE        PIC X(2).
           05  TARF-TARIFF-NO             PIC X(12).
           05  TARF-FLEET-REF             PIC X(16).
           05  TARF-CANCELLED-FLAG        PIC X.
           05  TARF-EXPIRY-DATE           PIC 9(8).
           05  TARF-EXPIRY-DATE-R REDEFINES TARF-EXPIRY-DATE.
               10  TARF-YYYY  PIC 9(4).
               10  TARF-MM    PIC 99.
               10  TARF-DD    PIC 99.
           05  TARF-REMARKS               PIC X(120).
           05  TARF-CURRENCY-CODE         PIC X(3).
           05  TARF-CREATED-BY            PIC X(12).
           05  TARF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TARF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TARF-APPROVED-FLAG         PIC X.
           05  TARF-VESSEL-NAME           PIC X(40).
           05  TARF-BROKER-REF            PIC X(14).
           05  TARF-FILLER          PIC X(33).
