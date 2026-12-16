<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-carrier-edit: fleet carrier for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Carrier" />
</jsp:include>
<div class="qnm-page qnm-fleet-carrier">
  <h1>Fleet Carrier</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Carrier no</th>
      <th>Fleet ref</th>
      <th>Sum insured</th>
      <th>Contact email</th>
      <th>Cancelled flag</th>
      <th>Insured name</th>
      <th>Approved flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetCarrierList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.carrierNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(fleetCarrier.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(fleetCarrier.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetCarrier.ratePct == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCarrier.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetCarrier.quantity == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCarrier.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetCarrier.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-carrier.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCarrier.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-carrier.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(fleetCarrier.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetCarrier.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(fleetCarrier.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${fleetCarrier.fleetRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-carrier.fleet-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(fleetCarrier.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${fleetCarrier.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-carrier.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCarrier.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-carrier.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(fleetCarrier.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(fleetCarrier.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${fleetCarrier.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-carrier.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetCarrier.sumInsured == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCarrier.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="carrierNo">Carrier no</label>
    <input type="text" id="carrierNo" name="carrierNo" value="${fn:escapeXml(fleetCarrier.carrierNo)}" />
    <span class="hint"><fmt:message key="hint.carrier-no" /></span>
  </div>
  <c:if test="${fleetCarrier.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-carrier.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCarrier.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-carrier.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCarrier.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-carrier.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(fleetCarrier.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${fleetCarrier.quantity gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-carrier.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCarrier.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-carrier.lien-flag.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
