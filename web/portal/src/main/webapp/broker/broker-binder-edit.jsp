<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-binder-edit: broker binder after the broker amends the slip --%>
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
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(brokerBinder.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerBinder.currencyCode == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerBinder.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerBinder.reserveAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerBinder.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerBinder.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-binder.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${brokerBinder.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-binder.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerBinder.taxAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerBinder.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerBinder.taxAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerBinder.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerBinder.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-binder.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${brokerBinder.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-binder.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(brokerBinder.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerBinder.vesselName == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerBinder.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(brokerBinder.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerBinder.binderNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerBinder.binderNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerBinder.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-binder.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerBinder.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-binder.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerBinder.lineCount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerBinder.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(brokerBinder.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="binderNo">Binder no</label>
    <input type="text" id="binderNo" name="binderNo" value="${fn:escapeXml(brokerBinder.binderNo)}" />
    <span class="hint"><fmt:message key="hint.binder-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(brokerBinder.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${brokerBinder.binderNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-binder.binder-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerBinder.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-binder.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerBinder.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-binder.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerBinder.binderNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerBinder.binderNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerBinder.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-binder.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(brokerBinder.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerBinder.taxAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerBinder.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerBinder.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-binder.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(brokerBinder.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerBinder.binderNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerBinder.binderNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerBinder.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-binder.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${brokerBinder.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-binder.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(brokerBinder.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${brokerBinder.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-binder.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${brokerBinder.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-binder.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${brokerBinder.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-binder.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerBinder.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-binder.tax-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
