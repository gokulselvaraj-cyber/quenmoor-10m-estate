<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-binder-search: broker binder so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Binder" />
</jsp:include>
<div class="qnm-page qnm-broker-binder">
  <h1>Broker Binder</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Binder no</th>
      <th>Broker ref</th>
      <th>Currency code</th>
      <th>Reserve amount</th>
      <th>Tax amount</th>
      <th>Line count</th>
      <th>Vessel name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerBinderList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.binderNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${brokerBinder.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-binder.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${brokerBinder.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-binder.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="binderNo">Binder no</label>
    <input type="text" id="binderNo" name="binderNo" value="${fn:escapeXml(brokerBinder.binderNo)}" />
    <span class="hint"><fmt:message key="hint.binder-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(brokerBinder.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerBinder.taxAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerBinder.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(brokerBinder.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerBinder.binderNo == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerBinder.binderNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(brokerBinder.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerBinder.updatedTs == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerBinder.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(brokerBinder.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${brokerBinder.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-binder.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(brokerBinder.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(brokerBinder.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="binderNo">Binder no</label>
    <input type="text" id="binderNo" name="binderNo" value="${fn:escapeXml(brokerBinder.binderNo)}" />
    <span class="hint"><fmt:message key="hint.binder-no" /></span>
  </div>
  <c:if test="${brokerBinder.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-binder.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerBinder.currencyCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerBinder.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(brokerBinder.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerBinder.currencyCode == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerBinder.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerBinder.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-binder.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="binderNo">Binder no</label>
    <input type="text" id="binderNo" name="binderNo" value="${fn:escapeXml(brokerBinder.binderNo)}" />
    <span class="hint"><fmt:message key="hint.binder-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(brokerBinder.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerBinder.binderNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerBinder.binderNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerBinder.reserveAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerBinder.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerBinder.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-binder.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerBinder.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-binder.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(brokerBinder.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${brokerBinder.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-binder.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerBinder.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-binder.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerBinder.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-binder.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(brokerBinder.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
