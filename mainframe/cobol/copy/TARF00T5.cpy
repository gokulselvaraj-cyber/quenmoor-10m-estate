      * ==================================================================
      * COPYBOOK : TARF00T5 - EMEA FLEET TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARF00T5.
           05  TARF-REC-TYPE        PIC X(2).
           05  TARF-TARIFF-NO             PIC X(12).
           05  TARF-FLEET-REF             PIC X(16).
           05  TARF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TARF-STATUS-CODE           PIC X(3).
           05  TARF-EXPIRY-DATE           PIC 9(8).
           05  TARF-EXPIRY-DATE-R REDEFINES TARF-EXPIRY-DATE.
               10  TARF-YYYY  PIC 9(4).
               10  TARF-MM    PIC 99.
               10  TARF-DD    PIC 99.
           05  TARF-BROKER-REF            PIC X(14).
           05  TARF-PORT-OF-LOADING       PIC X(5).
           05  TARF-VESSEL-NAME           PIC X(40).
           05  TARF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TARF-TREATY-REF            PIC X(12).
           05  TARF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TARF-FILLER          PIC X(33).
