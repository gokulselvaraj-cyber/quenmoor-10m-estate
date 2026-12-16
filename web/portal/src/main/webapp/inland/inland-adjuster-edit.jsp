<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-adjuster-edit: inland adjuster when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Adjuster" />
</jsp:include>
<div class="qnm-page qnm-inland-adjuster">
  <h1>Inland Adjuster</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Adjuster no</th>
      <th>Inland ref</th>
      <th>Tax amount</th>
      <th>Treaty ref</th>
      <th>Insured name</th>
      <th>Created ts</th>
      <th>Line count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandAdjusterList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.adjusterNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.lineCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${inlandAdjuster.priority gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-adjuster.priority.notice" />
    </div>
  </c:if>
  <c:if test="${inlandAdjuster.adjusterNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-adjuster.adjuster-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandAdjuster.priority == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandAdjuster.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandAdjuster.priority gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-adjuster.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandAdjuster.expiryDate == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandAdjuster.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(inlandAdjuster.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(inlandAdjuster.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${inlandAdjuster.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-adjuster.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandAdjuster.treatyRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandAdjuster.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandAdjuster.treatyRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandAdjuster.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(inlandAdjuster.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${inlandAdjuster.inlandRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-adjuster.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandAdjuster.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-adjuster.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(inlandAdjuster.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${inlandAdjuster.adjusterNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-adjuster.adjuster-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandAdjuster.adjusterNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-adjuster.adjuster-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
