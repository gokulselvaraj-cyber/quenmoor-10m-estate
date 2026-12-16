<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-insured-search: inland insured when the vessel changes flag --%>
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
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(inlandInsured.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${inlandInsured.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-insured.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandInsured.lienFlag == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandInsured.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandInsured.settlementDate == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandInsured.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(inlandInsured.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandInsured.netAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandInsured.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandInsured.insuredNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-insured.insured-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandInsured.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-insured.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${inlandInsured.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-insured.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandInsured.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-insured.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(inlandInsured.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${inlandInsured.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-insured.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandInsured.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-insured.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(inlandInsured.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${inlandInsured.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-insured.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandInsured.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:if test="${inlandInsured.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-insured.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${inlandInsured.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-insured.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${inlandInsured.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-insured.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandInsured.insuredNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandInsured.insuredNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandInsured.lienFlag == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandInsured.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandInsured.inlandRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-insured.inland-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandInsured.currencyCode == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandInsured.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandInsured.inlandRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandInsured.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandInsured.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-insured.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandInsured.priority == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandInsured.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandInsured.taxAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandInsured.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandInsured.priority gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-insured.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandInsured.contactEmail == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandInsured.contactEmail}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
