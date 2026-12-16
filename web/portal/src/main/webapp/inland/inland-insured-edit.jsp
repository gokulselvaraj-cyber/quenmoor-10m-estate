<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-insured-edit: inland insured ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Insured" />
</jsp:include>
<div class="qnm-page qnm-inland-insured">
  <h1>Inland Insured</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Insured no</th>
      <th>Inland ref</th>
      <th>Priority</th>
      <th>Settlement date</th>
      <th>Created ts</th>
      <th>Approved flag</th>
      <th>Tax amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandInsuredList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.insuredNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${inlandInsured.insuredNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-insured.insured-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandInsured.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-insured.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredNo">Insured no</label>
    <input type="text" id="insuredNo" name="insuredNo" value="${fn:escapeXml(inlandInsured.insuredNo)}" />
    <span class="hint"><fmt:message key="hint.insured-no" /></span>
  </div>
  <c:if test="${inlandInsured.priority gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-insured.priority.notice" />
    </div>
  </c:if>
  <c:if test="${inlandInsured.insuredNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-insured.insured-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandInsured.portOfDischarge == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandInsured.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(inlandInsured.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${inlandInsured.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-insured.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandInsured.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(inlandInsured.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandInsured.inlandRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandInsured.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandInsured.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
