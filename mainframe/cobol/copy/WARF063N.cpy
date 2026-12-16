      * ==================================================================
      * COPYBOOK : WARF063N - APAC1FLEET WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARF063N.
           05  WARF-REC-TYPE        PIC X(2).
           05  WARF-WARRANTY-NO           PIC X(12).
           05  WARF-FLEET-REF             PIC X(10).
           05  WARF-VESSEL-NAME           PIC X(40).
           05  WARF-TREATY-REF            PIC X(12).
           05  WARF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARF-UPDATED-TS            PIC X(26).
           05  WARF-PORT-OF-LOADING       PIC X(5).
           05  WARF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARF-FILLER          PIC X(27).
