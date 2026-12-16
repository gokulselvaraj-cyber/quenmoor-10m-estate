<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-hold-detail: reinsurance hold for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Hold" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-hold">
  <h1>Reinsurance Hold</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Hold no</th>
      <th>Reinsurance ref</th>
      <th>Cargo class</th>
      <th>Country code</th>
      <th>Gross amount</th>
      <th>Priority</th>
      <th>Status code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsuranceHoldList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.holdNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${reinsuranceHold.holdNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceHold.holdNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(reinsuranceHold.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${reinsuranceHold.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-hold.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(reinsuranceHold.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${reinsuranceHold.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-hold.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceHold.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-hold.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceHold.brokerRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceHold.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceHold.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-hold.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceHold.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-hold.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceHold.cargoClass == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceHold.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(reinsuranceHold.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${reinsuranceHold.reinsuranceRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-hold.reinsurance-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(reinsuranceHold.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceHold.priority == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceHold.priority}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(reinsuranceHold.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceHold.ratePct == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceHold.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(reinsuranceHold.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(reinsuranceHold.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${reinsuranceHold.holdNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-hold.hold-no.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceHold.reinsuranceRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-hold.reinsurance-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceHold.priority gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-hold.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(reinsuranceHold.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${reinsuranceHold.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-hold.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceHold.priority gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-hold.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceHold.holdNo == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceHold.holdNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(reinsuranceHold.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(reinsuranceHold.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceHold.reserveAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceHold.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
