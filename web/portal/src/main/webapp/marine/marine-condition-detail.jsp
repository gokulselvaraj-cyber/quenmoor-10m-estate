<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-condition-detail: marine condition for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Condition" />
</jsp:include>
<div class="qnm-page qnm-marine-condition">
  <h1>Marine Condition</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Condition no</th>
      <th>Marine ref</th>
      <th>Quantity</th>
      <th>Voyage ref</th>
      <th>Reserve amount</th>
      <th>Tax amount</th>
      <th>Peril code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineConditionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.conditionNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.perilCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(marineCondition.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${marineCondition.conditionNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-condition.condition-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineCondition.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-condition.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(marineCondition.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${marineCondition.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-condition.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineCondition.marineRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCondition.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineCondition.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-condition.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="conditionNo">Condition no</label>
    <input type="text" id="conditionNo" name="conditionNo" value="${fn:escapeXml(marineCondition.conditionNo)}" />
    <span class="hint"><fmt:message key="hint.condition-no" /></span>
  </div>
  <c:choose>
    <c:when test="${marineCondition.countryCode == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCondition.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineCondition.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-condition.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(marineCondition.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:choose>
    <c:when test="${marineCondition.createdTs == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCondition.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineCondition.marineRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-condition.marine-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineCondition.voyageRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCondition.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineCondition.conditionNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-condition.condition-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineCondition.conditionNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-condition.condition-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineCondition.conditionNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-condition.condition-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineCondition.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-condition.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${marineCondition.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-condition.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineCondition.voyageRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCondition.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineCondition.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <c:if test="${marineCondition.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-condition.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineCondition.quantity == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCondition.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(marineCondition.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${marineCondition.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-condition.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(marineCondition.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${marineCondition.createdTs == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCondition.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineCondition.quantity == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCondition.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineCondition.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-condition.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineCondition.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-condition.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="conditionNo">Condition no</label>
    <input type="text" id="conditionNo" name="conditionNo" value="${fn:escapeXml(marineCondition.conditionNo)}" />
    <span class="hint"><fmt:message key="hint.condition-no" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
