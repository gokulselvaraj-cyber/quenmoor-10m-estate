<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-transit-cancellation-list: emea transit cancellation for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Transit Cancellation" />
</jsp:include>
<div class="qnm-page qnm-emea-transit-cancellation">
  <h1>Emea Transit Cancellation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Cancellation no</th>
      <th>Transit ref</th>
      <th>Reserve amount</th>
      <th>Tax amount</th>
      <th>Port of loading</th>
      <th>Peril code</th>
      <th>Country code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaTransitCancellationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.cancellationNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${emeaTransitCancellation.reserveAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitCancellation.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaTransitCancellation.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-cancellation.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaTransitCancellation.lienFlag == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitCancellation.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(emeaTransitCancellation.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${emeaTransitCancellation.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-transit-cancellation.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitCancellation.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-cancellation.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(emeaTransitCancellation.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancellationNo">Cancellation no</label>
    <input type="text" id="cancellationNo" name="cancellationNo" value="${fn:escapeXml(emeaTransitCancellation.cancellationNo)}" />
    <span class="hint"><fmt:message key="hint.cancellation-no" /></span>
  </div>
  <c:if test="${emeaTransitCancellation.transitRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-cancellation.transit-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaTransitCancellation.reserveAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitCancellation.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaTransitCancellation.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-cancellation.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitCancellation.cancellationNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-transit-cancellation.cancellation-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(emeaTransitCancellation.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaTransitCancellation.perilCode == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitCancellation.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaTransitCancellation.taxAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitCancellation.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaTransitCancellation.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-cancellation.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitCancellation.transitRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-cancellation.transit-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaTransitCancellation.approvedFlag == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitCancellation.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaTransitCancellation.transitRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitCancellation.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(emeaTransitCancellation.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(emeaTransitCancellation.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaTransitCancellation.perilCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitCancellation.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaTransitCancellation.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-transit-cancellation.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitCancellation.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-transit-cancellation.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitCancellation.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-cancellation.settlement-date.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
