<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-transit-document-list: emea transit document for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Transit Document" />
</jsp:include>
<div class="qnm-page qnm-emea-transit-document">
  <h1>Emea Transit Document</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Document no</th>
      <th>Transit ref</th>
      <th>Updated ts</th>
      <th>Gross amount</th>
      <th>Expiry date</th>
      <th>Quantity</th>
      <th>Cancelled flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaTransitDocumentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.documentNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(emeaTransitDocument.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaTransitDocument.cancelledFlag == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitDocument.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaTransitDocument.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-document.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitDocument.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-document.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaTransitDocument.quantity == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitDocument.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(emeaTransitDocument.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${emeaTransitDocument.documentNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-document.document-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitDocument.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-document.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="documentNo">Document no</label>
    <input type="text" id="documentNo" name="documentNo" value="${fn:escapeXml(emeaTransitDocument.documentNo)}" />
    <span class="hint"><fmt:message key="hint.document-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(emeaTransitDocument.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${emeaTransitDocument.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-document.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaTransitDocument.quantity == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitDocument.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaTransitDocument.transitRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-document.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitDocument.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-transit-document.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaTransitDocument.containerCount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitDocument.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaTransitDocument.expiryDate == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitDocument.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaTransitDocument.transitRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-document.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitDocument.quantity gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-document.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaTransitDocument.cancelledFlag == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitDocument.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaTransitDocument.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-transit-document.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(emeaTransitDocument.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(emeaTransitDocument.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${emeaTransitDocument.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-document.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaTransitDocument.containerCount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitDocument.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(emeaTransitDocument.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaTransitDocument.cancelledFlag == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitDocument.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaTransitDocument.updatedTs == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitDocument.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaTransitDocument.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-transit-document.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="documentNo">Document no</label>
    <input type="text" id="documentNo" name="documentNo" value="${fn:escapeXml(emeaTransitDocument.documentNo)}" />
    <span class="hint"><fmt:message key="hint.document-no" /></span>
  </div>
  <c:if test="${emeaTransitDocument.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-document.container-count.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
