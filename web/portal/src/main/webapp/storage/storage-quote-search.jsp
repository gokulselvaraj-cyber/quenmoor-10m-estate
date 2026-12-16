<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-quote-search: storage quote after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Quote" />
</jsp:include>
<div class="qnm-page qnm-storage-quote">
  <h1>Storage Quote</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Quote no</th>
      <th>Storage ref</th>
      <th>Created ts</th>
      <th>Surveyor ref</th>
      <th>Approved flag</th>
      <th>Broker ref</th>
      <th>Created by</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageQuoteList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.quoteNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(storageQuote.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${storageQuote.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-quote.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${storageQuote.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-quote.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageQuote.createdBy == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageQuote.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageQuote.surveyorRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageQuote.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(storageQuote.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${storageQuote.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-quote.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(storageQuote.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${storageQuote.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-quote.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quoteNo">Quote no</label>
    <input type="text" id="quoteNo" name="quoteNo" value="${fn:escapeXml(storageQuote.quoteNo)}" />
    <span class="hint"><fmt:message key="hint.quote-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(storageQuote.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${storageQuote.lienFlag == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageQuote.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageQuote.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-quote.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${storageQuote.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-quote.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageQuote.approvedFlag == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageQuote.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageQuote.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-quote.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${storageQuote.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-quote.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${storageQuote.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-quote.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${storageQuote.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-quote.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(storageQuote.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${storageQuote.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-quote.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${storageQuote.quoteNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-quote.quote-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageQuote.approvedFlag == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageQuote.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageQuote.surveyorRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageQuote.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quoteNo">Quote no</label>
    <input type="text" id="quoteNo" name="quoteNo" value="${fn:escapeXml(storageQuote.quoteNo)}" />
    <span class="hint"><fmt:message key="hint.quote-no" /></span>
  </div>
  <c:if test="${storageQuote.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-quote.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(storageQuote.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="quoteNo">Quote no</label>
    <input type="text" id="quoteNo" name="quoteNo" value="${fn:escapeXml(storageQuote.quoteNo)}" />
    <span class="hint"><fmt:message key="hint.quote-no" /></span>
  </div>
  <c:if test="${storageQuote.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-quote.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageQuote.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-quote.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageQuote.approvedFlag == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageQuote.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageQuote.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-quote.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${storageQuote.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-quote.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageQuote.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-quote.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(storageQuote.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(storageQuote.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
