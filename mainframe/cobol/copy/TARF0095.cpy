      * ==================================================================
      * COPYBOOK : TARF0095 - FLEET TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARF0095.
           05  TARF-REC-TYPE        PIC X(2).
           05  TARF-TARIFF-NO             PIC X(12).
           05  TARF-FLEET-REF             PIC X(12).
           05  TARF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TARF-TREATY-REF            PIC X(12).
           05  TARF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TARF-VOYAGE-REF            PIC X(16).
           05  TARF-CONTACT-EMAIL         PIC X(80).
           05  TARF-PRIORITY              PIC S9(9) COMP.
           05  TARF-CANCELLED-FLAG        PIC X.
           05  TARF-INSURED-NAME          PIC X(60).
           05  TARF-EFFECTIVE-DATE        PIC 9(8).
           05  TARF-EFFECTIVE-DATE-R REDEFINES TARF-EFFECTIVE-DATE.
               10  TARF-YYYY  PIC 9(4).
               10  TARF-MM    PIC 99.
               10  TARF-DD    PIC 99.
           05  TARF-CARGO-CLASS           PIC X(4).
           05  TARF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TARF-PORT-OF-DISCHARGE     PIC X(5).
           05  TARF-FILLER          PIC X(33).
