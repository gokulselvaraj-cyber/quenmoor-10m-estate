<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-endorsement-detail: inland endorsement when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Endorsement" />
</jsp:include>
<div class="qnm-page qnm-inland-endorsement">
  <h1>Inland Endorsement</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Endorsement no</th>
      <th>Inland ref</th>
      <th>Created ts</th>
      <th>Net amount</th>
      <th>Lien flag</th>
      <th>Expiry date</th>
      <th>Container count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandEndorsementList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.endorsementNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.containerCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${inlandEndorsement.netAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandEndorsement.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandEndorsement.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-endorsement.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(inlandEndorsement.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandEndorsement.expiryDate == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandEndorsement.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandEndorsement.inlandRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandEndorsement.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandEndorsement.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-endorsement.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandEndorsement.expiryDate == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandEndorsement.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandEndorsement.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-endorsement.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(inlandEndorsement.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandEndorsement.containerCount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandEndorsement.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(inlandEndorsement.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${inlandEndorsement.endorsementNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-endorsement.endorsement-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandEndorsement.expiryDate == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandEndorsement.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandEndorsement.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-endorsement.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(inlandEndorsement.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandEndorsement.vesselName == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandEndorsement.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(inlandEndorsement.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${inlandEndorsement.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-endorsement.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${inlandEndorsement.endorsementNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-endorsement.endorsement-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandEndorsement.endorsementNo == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandEndorsement.endorsementNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(inlandEndorsement.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="endorsementNo">Endorsement no</label>
    <input type="text" id="endorsementNo" name="endorsementNo" value="${fn:escapeXml(inlandEndorsement.endorsementNo)}" />
    <span class="hint"><fmt:message key="hint.endorsement-no" /></span>
  </div>
  <c:if test="${inlandEndorsement.inlandRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-endorsement.inland-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandEndorsement.vesselName == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandEndorsement.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(inlandEndorsement.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
