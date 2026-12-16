<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-inland-document-list: emea inland document for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Inland Document" />
</jsp:include>
<div class="qnm-page qnm-emea-inland-document">
  <h1>Emea Inland Document</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Document no</th>
      <th>Inland ref</th>
      <th>Deductible amount</th>
      <th>Reserve amount</th>
      <th>Expiry date</th>
      <th>Gross amount</th>
      <th>Sum insured</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaInlandDocumentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.documentNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(emeaInlandDocument.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${emeaInlandDocument.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-document.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaInlandDocument.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-document.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaInlandDocument.inlandRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-document.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaInlandDocument.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-inland-document.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(emeaInlandDocument.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${emeaInlandDocument.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-inland-document.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(emeaInlandDocument.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(emeaInlandDocument.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${emeaInlandDocument.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-document.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaInlandDocument.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-inland-document.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaInlandDocument.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-inland-document.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${emeaInlandDocument.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-inland-document.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaInlandDocument.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-document.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaInlandDocument.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${emeaInlandDocument.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-document.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaInlandDocument.voyageRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandDocument.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="documentNo">Document no</label>
    <input type="text" id="documentNo" name="documentNo" value="${fn:escapeXml(emeaInlandDocument.documentNo)}" />
    <span class="hint"><fmt:message key="hint.document-no" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaInlandDocument.vesselName == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandDocument.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(emeaInlandDocument.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaInlandDocument.deductibleAmount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandDocument.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(emeaInlandDocument.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaInlandDocument.expiryDate == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandDocument.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(emeaInlandDocument.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(emeaInlandDocument.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(emeaInlandDocument.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaInlandDocument.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(emeaInlandDocument.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(emeaInlandDocument.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${emeaInlandDocument.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-inland-document.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${emeaInlandDocument.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-inland-document.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaInlandDocument.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-inland-document.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaInlandDocument.expiryDate == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandDocument.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaInlandDocument.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-inland-document.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaInlandDocument.vesselName == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandDocument.vesselName}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
