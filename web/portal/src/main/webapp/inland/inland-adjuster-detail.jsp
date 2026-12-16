<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-adjuster-detail: inland adjuster for the monthly bordereau --%>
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
  <c:if test="${inlandAdjuster.priority gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-adjuster.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandAdjuster.remarks == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandAdjuster.remarks}</span>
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
  <c:if test="${inlandAdjuster.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-adjuster.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandAdjuster.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandAdjuster.cargoClass == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandAdjuster.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandAdjuster.inlandRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandAdjuster.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(inlandAdjuster.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandAdjuster.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(inlandAdjuster.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandAdjuster.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandAdjuster.adjusterNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandAdjuster.adjusterNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="adjusterNo">Adjuster no</label>
    <input type="text" id="adjusterNo" name="adjusterNo" value="${fn:escapeXml(inlandAdjuster.adjusterNo)}" />
    <span class="hint"><fmt:message key="hint.adjuster-no" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandAdjuster.expiryDate == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandAdjuster.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandAdjuster.priority == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandAdjuster.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandAdjuster.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-adjuster.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandAdjuster.taxAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandAdjuster.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(inlandAdjuster.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${inlandAdjuster.inlandRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-adjuster.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandAdjuster.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-adjuster.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${inlandAdjuster.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-adjuster.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandAdjuster.priority == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandAdjuster.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandAdjuster.treatyRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandAdjuster.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandAdjuster.adjusterNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-adjuster.adjuster-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(inlandAdjuster.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(inlandAdjuster.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandAdjuster.inlandRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandAdjuster.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandAdjuster.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-adjuster.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${inlandAdjuster.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-adjuster.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${inlandAdjuster.priority gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-adjuster.priority.notice" />
    </div>
  </c:if>
  <c:if test="${inlandAdjuster.quantity gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-adjuster.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandAdjuster.taxAmount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandAdjuster.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandAdjuster.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-adjuster.treaty-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
