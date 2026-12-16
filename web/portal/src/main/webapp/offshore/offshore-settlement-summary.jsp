<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-settlement-summary: offshore settlement once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Settlement" />
</jsp:include>
<div class="qnm-page qnm-offshore-settlement">
  <h1>Offshore Settlement</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Settlement no</th>
      <th>Offshore ref</th>
      <th>Port of discharge</th>
      <th>Reserve amount</th>
      <th>Tax amount</th>
      <th>Priority</th>
      <th>Created by</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreSettlementList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.settlementNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(offshoreSettlement.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(offshoreSettlement.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${offshoreSettlement.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-settlement.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreSettlement.brokerRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreSettlement.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreSettlement.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-settlement.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreSettlement.settlementNo == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreSettlement.settlementNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(offshoreSettlement.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreSettlement.brokerRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreSettlement.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreSettlement.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-settlement.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreSettlement.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-settlement.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(offshoreSettlement.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${offshoreSettlement.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-settlement.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreSettlement.priority gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-settlement.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreSettlement.containerCount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreSettlement.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreSettlement.reserveAmount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreSettlement.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreSettlement.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-settlement.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreSettlement.settlementDate == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreSettlement.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementNo">Settlement no</label>
    <input type="text" id="settlementNo" name="settlementNo" value="${fn:escapeXml(offshoreSettlement.settlementNo)}" />
    <span class="hint"><fmt:message key="hint.settlement-no" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreSettlement.brokerRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreSettlement.brokerRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
