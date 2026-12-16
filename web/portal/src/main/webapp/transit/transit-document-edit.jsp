<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-document-edit: transit document once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Document" />
</jsp:include>
<div class="qnm-page qnm-transit-document">
  <h1>Transit Document</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Document no</th>
      <th>Transit ref</th>
      <th>Approved flag</th>
      <th>Peril code</th>
      <th>Cancelled flag</th>
      <th>Quantity</th>
      <th>Line count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitDocumentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.documentNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(transitDocument.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${transitDocument.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-document.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitDocument.grossWeightKg == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitDocument.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitDocument.taxAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitDocument.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitDocument.vesselName == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitDocument.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitDocument.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-document.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${transitDocument.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-document.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(transitDocument.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${transitDocument.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-document.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${transitDocument.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-document.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitDocument.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-document.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${transitDocument.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-document.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${transitDocument.documentNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-document.document-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitDocument.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-document.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${transitDocument.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-document.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(transitDocument.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${transitDocument.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-document.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(transitDocument.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${transitDocument.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-document.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${transitDocument.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-document.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(transitDocument.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${transitDocument.lineCount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitDocument.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitDocument.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-document.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${transitDocument.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-document.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(transitDocument.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(transitDocument.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${transitDocument.quantity == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitDocument.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitDocument.approvedFlag == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitDocument.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitDocument.quantity gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-document.quantity.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
