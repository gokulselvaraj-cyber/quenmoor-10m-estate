      * ==================================================================
      * COPYBOOK : CARF07C8 - IBERIA1FLEET CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARF07C8.
           05  CARF-REC-TYPE        PIC X(2).
           05  CARF-CARRIER-NO            PIC X(12).
           05  CARF-FLEET-REF             PIC X(12).
           05  CARF-CONTACT-EMAIL         PIC X(80).
           05  CARF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARF-EXPIRY-DATE           PIC 9(8).
           05  CARF-EXPIRY-DATE-R REDEFINES CARF-EXPIRY-DATE.
               10  CARF-YYYY  PIC 9(4).
               10  CARF-MM    PIC 99.
               10  CARF-DD    PIC 99.
           05  CARF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CARF-INSURED-NAME          PIC X(60).
           05  CARF-VESSEL-NAME           PIC X(40).
           05  CARF-COUNTRY-CODE          PIC X(2).
           05  CARF-SETTLEMENT-DATE       PIC 9(8).
           05  CARF-SETTLEMENT-DATE-R REDEFINES CARF-SETTLEMENT-DATE.
               10  CARF-YYYY  PIC 9(4).
               10  CARF-MM    PIC 99.
               10  CARF-DD    PIC 99.
           05  CARF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CARF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CARF-FILLER          PIC X(24).
