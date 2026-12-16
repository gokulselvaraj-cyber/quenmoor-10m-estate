      * ==================================================================
      * COPYBOOK : TARF0595 - EMEA1FLEET TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARF0595.
           05  TARF-REC-TYPE        PIC X(2).
           05  TARF-TARIFF-NO             PIC X(12).
           05  TARF-FLEET-REF             PIC X(10).
           05  TARF-CARGO-CLASS           PIC X(4).
           05  TARF-EXPIRY-DATE           PIC 9(8).
           05  TARF-EXPIRY-DATE-R REDEFINES TARF-EXPIRY-DATE.
               10  TARF-YYYY  PIC 9(4).
               10  TARF-MM    PIC 99.
               10  TARF-DD    PIC 99.
           05  TARF-PRIORITY              PIC S9(9) COMP.
           05  TARF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARF-QUANTITY              PIC S9(9) COMP.
           05  TARF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TARF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TARF-STATUS-CODE           PIC X(3).
           05  TARF-APPROVED-FLAG         PIC X.
           05  TARF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TARF-FILLER          PIC X(33).
