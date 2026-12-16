<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-hull-deductible-list: emea hull deductible once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Hull Deductible" />
</jsp:include>
<div class="qnm-page qnm-emea-hull-deductible">
  <h1>Emea Hull Deductible</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Deductible no</th>
      <th>Hull ref</th>
      <th>Priority</th>
      <th>Expiry date</th>
      <th>Contact email</th>
      <th>Net amount</th>
      <th>Voyage ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaHullDeductibleList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.deductibleNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(emeaHullDeductible.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaHullDeductible.priority == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullDeductible.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaHullDeductible.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-hull-deductible.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullDeductible.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-hull-deductible.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaHullDeductible.netAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullDeductible.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaHullDeductible.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-deductible.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaHullDeductible.deductibleAmount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullDeductible.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaHullDeductible.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-deductible.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaHullDeductible.deductibleNo == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullDeductible.deductibleNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaHullDeductible.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-hull-deductible.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaHullDeductible.deductibleAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullDeductible.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaHullDeductible.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-hull-deductible.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullDeductible.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-deductible.deductible-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
