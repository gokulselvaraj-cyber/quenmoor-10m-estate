      * ==================================================================
      * COPYBOOK : WARF08BN - GULF1FLEET WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARF08BN.
           05  WARF-REC-TYPE        PIC X(2).
           05  WARF-WARRANTY-NO           PIC X(12).
           05  WARF-FLEET-REF             PIC X(10).
           05  WARF-VOYAGE-REF            PIC X(16).
           05  WARF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  WARF-SETTLEMENT-DATE       PIC 9(8).
           05  WARF-SETTLEMENT-DATE-R REDEFINES WARF-SETTLEMENT-DATE.
               10  WARF-YYYY  PIC 9(4).
               10  WARF-MM    PIC 99.
               10  WARF-DD    PIC 99.
           05  WARF-BROKER-REF            PIC X(14).
           05  WARF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARF-EXPIRY-DATE           PIC 9(8).
           05  WARF-EXPIRY-DATE-R REDEFINES WARF-EXPIRY-DATE.
               10  WARF-YYYY  PIC 9(4).
               10  WARF-MM    PIC 99.
               10  WARF-DD    PIC 99.
           05  WARF-COUNTRY-CODE          PIC X(2).
           05  WARF-TREATY-REF            PIC X(12).
           05  WARF-FILLER          PIC X(27).
