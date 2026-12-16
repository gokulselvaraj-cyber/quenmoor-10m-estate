<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-settlement-detail: fleet settlement so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Settlement" />
</jsp:include>
<div class="qnm-page qnm-fleet-settlement">
  <h1>Fleet Settlement</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Settlement no</th>
      <th>Fleet ref</th>
      <th>Sum insured</th>
      <th>Voyage ref</th>
      <th>Port of loading</th>
      <th>Expiry date</th>
      <th>Effective date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetSettlementList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.settlementNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${fleetSettlement.settlementNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-settlement.settlement-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetSettlement.brokerRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetSettlement.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetSettlement.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-settlement.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${fleetSettlement.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-settlement.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${fleetSettlement.fleetRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-settlement.fleet-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetSettlement.perilCode == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetSettlement.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(fleetSettlement.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetSettlement.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetSettlement.reserveAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetSettlement.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetSettlement.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-settlement.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(fleetSettlement.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${fleetSettlement.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-settlement.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetSettlement.perilCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetSettlement.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetSettlement.voyageRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetSettlement.voyageRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
