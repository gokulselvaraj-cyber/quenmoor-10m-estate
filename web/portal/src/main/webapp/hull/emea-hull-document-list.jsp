<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-hull-document-list: emea hull document when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Hull Document" />
</jsp:include>
<div class="qnm-page qnm-emea-hull-document">
  <h1>Emea Hull Document</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Document no</th>
      <th>Hull ref</th>
      <th>Broker ref</th>
      <th>Voyage ref</th>
      <th>Remarks</th>
      <th>Deductible amount</th>
      <th>Effective date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaHullDocumentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.documentNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaHullDocument.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-hull-document.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(emeaHullDocument.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="documentNo">Document no</label>
    <input type="text" id="documentNo" name="documentNo" value="${fn:escapeXml(emeaHullDocument.documentNo)}" />
    <span class="hint"><fmt:message key="hint.document-no" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaHullDocument.effectiveDate == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullDocument.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaHullDocument.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-hull-document.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaHullDocument.priority == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullDocument.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaHullDocument.createdTs == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullDocument.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaHullDocument.taxAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullDocument.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(emeaHullDocument.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(emeaHullDocument.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(emeaHullDocument.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaHullDocument.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${emeaHullDocument.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-document.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullDocument.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-hull-document.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaHullDocument.quantity == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullDocument.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaHullDocument.priority == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullDocument.priority}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(emeaHullDocument.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${emeaHullDocument.documentNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-hull-document.document-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(emeaHullDocument.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(emeaHullDocument.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(emeaHullDocument.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaHullDocument.quantity == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullDocument.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(emeaHullDocument.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(emeaHullDocument.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${emeaHullDocument.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-hull-document.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullDocument.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-hull-document.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullDocument.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-document.broker-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
