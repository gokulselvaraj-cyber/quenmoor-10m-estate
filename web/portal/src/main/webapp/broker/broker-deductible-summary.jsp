<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-deductible-summary: broker deductible once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Deductible" />
</jsp:include>
<div class="qnm-page qnm-broker-deductible">
  <h1>Broker Deductible</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Deductible no</th>
      <th>Broker ref</th>
      <th>Settlement date</th>
      <th>Cancelled flag</th>
      <th>Currency code</th>
      <th>Treaty ref</th>
      <th>Line count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerDeductibleList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.deductibleNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${brokerDeductible.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-deductible.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(brokerDeductible.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(brokerDeductible.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerDeductible.currencyCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerDeductible.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(brokerDeductible.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerDeductible.currencyCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerDeductible.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(brokerDeductible.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${brokerDeductible.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-deductible.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(brokerDeductible.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerDeductible.brokerRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerDeductible.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerDeductible.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-deductible.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(brokerDeductible.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerDeductible.brokerRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerDeductible.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerDeductible.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-deductible.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerDeductible.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-deductible.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${brokerDeductible.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-deductible.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(brokerDeductible.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(brokerDeductible.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${brokerDeductible.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-deductible.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${brokerDeductible.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-deductible.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerDeductible.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-deductible.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${brokerDeductible.deductibleNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-deductible.deductible-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerDeductible.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-deductible.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerDeductible.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-deductible.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleNo">Deductible no</label>
    <input type="text" id="deductibleNo" name="deductibleNo" value="${fn:escapeXml(brokerDeductible.deductibleNo)}" />
    <span class="hint"><fmt:message key="hint.deductible-no" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerDeductible.settlementDate == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerDeductible.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerDeductible.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-deductible.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerDeductible.lineCount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerDeductible.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerDeductible.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-deductible.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(brokerDeductible.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
