<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-condition-list: broker condition so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Condition" />
</jsp:include>
<div class="qnm-page qnm-broker-condition">
  <h1>Broker Condition</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Condition no</th>
      <th>Broker ref</th>
      <th>Country code</th>
      <th>Sum insured</th>
      <th>Tax amount</th>
      <th>Reserve amount</th>
      <th>Cancelled flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerConditionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.conditionNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(brokerCondition.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${brokerCondition.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-condition.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(brokerCondition.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(brokerCondition.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${brokerCondition.priority gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-condition.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(brokerCondition.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerCondition.updatedTs == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerCondition.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerCondition.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-condition.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCondition.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-condition.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCondition.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-condition.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerCondition.lienFlag == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerCondition.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerCondition.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-condition.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerCondition.reserveAmount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerCondition.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerCondition.createdBy == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerCondition.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerCondition.sumInsured == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerCondition.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerCondition.priority gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-condition.priority.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCondition.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-condition.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCondition.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-condition.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(brokerCondition.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${brokerCondition.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-condition.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(brokerCondition.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${brokerCondition.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-condition.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerCondition.brokerRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerCondition.brokerRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
