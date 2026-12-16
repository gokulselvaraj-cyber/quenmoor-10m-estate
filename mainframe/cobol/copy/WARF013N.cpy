      * ==================================================================
      * COPYBOOK : WARF013N - EMEA FLEET WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARF013N.
           05  WARF-REC-TYPE        PIC X(2).
           05  WARF-WARRANTY-NO           PIC X(12).
           05  WARF-FLEET-REF             PIC X(10).
           05  WARF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  WARF-REMARKS               PIC X(120).
           05  WARF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARF-CURRENCY-CODE         PIC X(3).
           05  WARF-PORT-OF-DISCHARGE     PIC X(5).
           05  WARF-BROKER-REF            PIC X(14).
           05  WARF-LINE-COUNT            PIC S9(9) COMP.
           05  WARF-EFFECTIVE-DATE        PIC 9(8).
           05  WARF-EFFECTIVE-DATE-R REDEFINES WARF-EFFECTIVE-DATE.
               10  WARF-YYYY  PIC 9(4).
               10  WARF-MM    PIC 99.
               10  WARF-DD    PIC 99.
           05  WARF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARF-TREATY-REF            PIC X(12).
           05  WARF-CONTACT-EMAIL         PIC X(80).
           05  WARF-PERIL-CODE            PIC X(4).
           05  WARF-FILLER          PIC X(27).
