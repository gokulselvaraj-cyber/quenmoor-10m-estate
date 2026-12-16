<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-reserve-detail: broker reserve before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Reserve" />
</jsp:include>
<div class="qnm-page qnm-broker-reserve">
  <h1>Broker Reserve</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Reserve no</th>
      <th>Broker ref</th>
      <th>Gross weight kg</th>
      <th>Voyage ref</th>
      <th>Peril code</th>
      <th>Tax amount</th>
      <th>Rate pct</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerReserveList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.reserveNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${brokerReserve.cancelledFlag == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerReserve.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerReserve.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-reserve.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${brokerReserve.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-reserve.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerReserve.brokerRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerReserve.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerReserve.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-reserve.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(brokerReserve.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${brokerReserve.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-reserve.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${brokerReserve.reserveNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-reserve.reserve-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerReserve.brokerRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerReserve.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerReserve.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-reserve.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerReserve.quantity == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerReserve.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerReserve.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-reserve.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(brokerReserve.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${brokerReserve.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-reserve.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(brokerReserve.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerReserve.treatyRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerReserve.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerReserve.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-reserve.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerReserve.contactEmail == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerReserve.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(brokerReserve.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${brokerReserve.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-reserve.contact-email.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
