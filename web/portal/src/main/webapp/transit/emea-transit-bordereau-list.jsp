<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-transit-bordereau-list: emea transit bordereau once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Transit Bordereau" />
</jsp:include>
<div class="qnm-page qnm-emea-transit-bordereau">
  <h1>Emea Transit Bordereau</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Bordereau no</th>
      <th>Transit ref</th>
      <th>Gross amount</th>
      <th>Effective date</th>
      <th>Settlement date</th>
      <th>Deductible amount</th>
      <th>Vessel name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaTransitBordereauList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.bordereauNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.vesselName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(emeaTransitBordereau.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(emeaTransitBordereau.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${emeaTransitBordereau.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-bordereau.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(emeaTransitBordereau.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:if test="${emeaTransitBordereau.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-bordereau.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitBordereau.bordereauNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-transit-bordereau.bordereau-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaTransitBordereau.settlementDate == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitBordereau.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaTransitBordereau.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-bordereau.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaTransitBordereau.transitRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitBordereau.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaTransitBordereau.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-bordereau.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(emeaTransitBordereau.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${emeaTransitBordereau.transitRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-bordereau.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitBordereau.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-transit-bordereau.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitBordereau.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-transit-bordereau.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaTransitBordereau.transitRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitBordereau.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaTransitBordereau.transitRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitBordereau.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaTransitBordereau.bordereauNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-bordereau.bordereau-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaTransitBordereau.bordereauNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitBordereau.bordereauNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(emeaTransitBordereau.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaTransitBordereau.effectiveDate == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitBordereau.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(emeaTransitBordereau.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${emeaTransitBordereau.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-bordereau.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaTransitBordereau.transitRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitBordereau.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaTransitBordereau.transitRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-bordereau.transit-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(emeaTransitBordereau.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(emeaTransitBordereau.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${emeaTransitBordereau.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-transit-bordereau.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitBordereau.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-bordereau.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaTransitBordereau.grossAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitBordereau.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaTransitBordereau.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-bordereau.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitBordereau.transitRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-bordereau.transit-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaTransitBordereau.bordereauNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitBordereau.bordereauNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
