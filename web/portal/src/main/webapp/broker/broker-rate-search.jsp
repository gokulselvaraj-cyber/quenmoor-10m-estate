<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-rate-search: broker rate for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Rate" />
</jsp:include>
<div class="qnm-page qnm-broker-rate">
  <h1>Broker Rate</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Rate no</th>
      <th>Broker ref</th>
      <th>Surveyor ref</th>
      <th>Cancelled flag</th>
      <th>Updated ts</th>
      <th>Line count</th>
      <th>Deductible amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerRateList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.rateNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(brokerRate.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerRate.treatyRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRate.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="rateNo">Rate no</label>
    <input type="text" id="rateNo" name="rateNo" value="${fn:escapeXml(brokerRate.rateNo)}" />
    <span class="hint"><fmt:message key="hint.rate-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(brokerRate.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(brokerRate.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${brokerRate.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-rate.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(brokerRate.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(brokerRate.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${brokerRate.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-rate.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(brokerRate.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(brokerRate.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${brokerRate.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-rate.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRate.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-rate.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerRate.deductibleAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRate.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerRate.countryCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRate.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="rateNo">Rate no</label>
    <input type="text" id="rateNo" name="rateNo" value="${fn:escapeXml(brokerRate.rateNo)}" />
    <span class="hint"><fmt:message key="hint.rate-no" /></span>
  </div>
  <c:if test="${brokerRate.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-rate.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRate.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-rate.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRate.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-rate.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(brokerRate.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerRate.deductibleAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRate.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="rateNo">Rate no</label>
    <input type="text" id="rateNo" name="rateNo" value="${fn:escapeXml(brokerRate.rateNo)}" />
    <span class="hint"><fmt:message key="hint.rate-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(brokerRate.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(brokerRate.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(brokerRate.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(brokerRate.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerRate.rateNo == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRate.rateNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
