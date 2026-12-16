<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-quote-detail: storage quote for the nightly close --%>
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
  <c:if test="${storageQuote.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-quote.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${storageQuote.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-quote.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${storageQuote.quoteNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-quote.quote-no.notice" />
    </div>
  </c:if>
  <c:if test="${storageQuote.quoteNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-quote.quote-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageQuote.storageRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageQuote.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageQuote.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-quote.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${storageQuote.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-quote.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageQuote.storageRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageQuote.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageQuote.lienFlag == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageQuote.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(storageQuote.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${storageQuote.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-quote.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${storageQuote.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-quote.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageQuote.deductibleAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageQuote.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageQuote.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-quote.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(storageQuote.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${storageQuote.storageRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageQuote.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(storageQuote.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${storageQuote.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-quote.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(storageQuote.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${storageQuote.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-quote.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageQuote.createdTs == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageQuote.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(storageQuote.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${storageQuote.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-quote.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${storageQuote.storageRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-quote.storage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageQuote.storageRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageQuote.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageQuote.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-quote.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageQuote.storageRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageQuote.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageQuote.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-quote.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(storageQuote.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${storageQuote.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-quote.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageQuote.createdBy == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageQuote.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(storageQuote.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(storageQuote.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(storageQuote.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${storageQuote.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-quote.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${storageQuote.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-quote.deductible-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
